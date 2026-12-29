/*
 * Duplikat-Finder – byte-identische Dateien erkennen
 * ===================================================
 * Drei Stufen, jede prüft nur, was die vorige nicht trennen konnte: gleiche Größe,
 * gleicher Anfang und gleiches Ende, gleiche SHA-256-Prüfsumme des ganzen Inhalts.
 * Prüfsummen ganzer Dateien bleiben in der Datenbank, solange Größe und
 * Änderungszeit gleich sind.
 */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "df_internal.h"

#define EDGE_BYTES 65536        /* so viel wird von Anfang und Ende gelesen */
#define CHUNK_BYTES (1 << 20)
#define HASH_THREADS 4          /* mehr parallele Leser bremsen Festplatten aus */

typedef struct {
    int file;                   /* Index in der Eingabe */
    bool ok;                    /* Prüfsumme liegt vor */
    uint8_t digest[DF_DIGEST_LEN];
} Cand;

typedef struct {
    const DfHashInput *in;
    Cand **todo;
    int ntodo;
    bool full;                  /* ganzer Inhalt statt Anfang und Ende */
    atomic_int next, done;
} HashJob;

static bool hash_range(int fd, GChecksum *sum, uint8_t *buf, long long from, long long len)
{
    while (len > 0 && !df_cancel) {
        ssize_t r = pread(fd, buf, (size_t)MIN(len, CHUNK_BYTES), from);
        if (r < 0 && errno == EINTR) continue;
        if (r <= 0) return false;               /* gekürzt oder nicht lesbar */
        g_checksum_update(sum, buf, r);
        from += r;
        len -= r;
    }
    return !df_cancel;
}

static bool hash_file(const char *path, long long size, bool full, uint8_t *buf, uint8_t *digest)
{
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return false;
    GChecksum *sum = g_checksum_new(G_CHECKSUM_SHA256);
    bool ok;
    if (full || size <= 2 * EDGE_BYTES)
        ok = hash_range(fd, sum, buf, 0, size);
    else
        ok = hash_range(fd, sum, buf, 0, EDGE_BYTES) &&
             hash_range(fd, sum, buf, size - EDGE_BYTES, EDGE_BYTES);
    if (ok) {
        gsize n = DF_DIGEST_LEN;
        g_checksum_get_digest(sum, digest, &n);
    }
    g_checksum_free(sum);
    close(fd);
    return ok;
}

static gpointer hash_thread(gpointer data)
{
    HashJob *j = data;
    uint8_t *buf = g_malloc(CHUNK_BYTES);
    while (!df_cancel) {
        int i = atomic_fetch_add(&j->next, 1);
        if (i >= j->ntodo) break;
        Cand *c = j->todo[i];
        c->ok = hash_file(j->in[c->file].path, j->in[c->file].size, j->full, buf, c->digest);
        atomic_fetch_add(&j->done, 1);
    }
    g_free(buf);
    return NULL;
}

/* Prüfsummen parallel berechnen; Fortschritt meldet der aufrufende Thread */
static void hash_all(HashJob *j)
{
    if (!j->ntodo) return;
    int n = MIN(HASH_THREADS, j->ntodo);
    GThread *th[HASH_THREADS];
    for (int i = 0; i < n; i++) th[i] = g_thread_new("hash", hash_thread, j);
    while (atomic_load(&j->done) < j->ntodo && !df_cancel) {
        if (df_fe.progress) df_fe.progress(DF_PHASE_IDENTICAL, atomic_load(&j->done), j->ntodo);
        g_usleep(50000);
    }
    for (int i = 0; i < n; i++) g_thread_join(th[i]);
}

static int cmp_size(const void *x, const void *y, void *ud)
{
    const DfHashInput *in = ud;
    const Cand *a = x, *b = y;
    long long sa = in[a->file].size, sb = in[b->file].size;
    if (sa != sb) return sa < sb ? -1 : 1;
    return a->file - b->file;
}

static int cmp_digest(const void *x, const void *y, void *ud)
{
    const DfHashInput *in = ud;
    const Cand *a = x, *b = y;
    long long sa = in[a->file].size, sb = in[b->file].size;
    if (sa != sb) return sa < sb ? -1 : 1;
    if (a->ok != b->ok) return a->ok ? -1 : 1;
    int d = memcmp(a->digest, b->digest, DF_DIGEST_LEN);
    return d ? d : a->file - b->file;
}

static bool same_size(const DfHashInput *in, const Cand *a, const Cand *b)
{
    return in[a->file].size == in[b->file].size;
}

static bool same_digest(const DfHashInput *in, const Cand *a, const Cand *b)
{
    return a->ok && b->ok && same_size(in, a, b) && !memcmp(a->digest, b->digest, DF_DIGEST_LEN);
}

/* Nur Einträge behalten, die mit einem Nachbarn übereinstimmen -> neue Anzahl */
static int keep_matching(const DfHashInput *in, Cand *c, int n,
                         bool (*same)(const DfHashInput *, const Cand *, const Cand *))
{
    int kept = 0;
    for (int i = 0, j; i < n; i = j) {
        for (j = i + 1; j < n && same(in, &c[i], &c[j]); j++) {}
        if (j - i < 2) continue;
        memmove(&c[kept], &c[i], sizeof *c * (size_t)(j - i));
        kept += j - i;
    }
    return kept;
}

int df_find_identical(const DfHashInput *in, int n, int *first)
{
    Cand *c = g_new0(Cand, MAX(n, 1));
    Cand **todo = g_new(Cand *, MAX(n, 1));
    for (int i = 0; i < n; i++) {
        c[i].file = i;
        first[i] = i;
    }

    /* 1. gleiche Größe */
    g_qsort_with_data(c, n, sizeof *c, cmp_size, (gpointer)in);
    int m = keep_matching(in, c, n, same_size);

    /* 2. Anfang und Ende */
    if (df_fe.phase && m) df_fe.phase(DF_PHASE_IDENTICAL, m);
    HashJob edge = {.in = in, .todo = todo};
    for (int i = 0; i < m; i++) todo[edge.ntodo++] = &c[i];
    hash_all(&edge);
    g_qsort_with_data(c, m, sizeof *c, cmp_digest, (gpointer)in);
    m = keep_matching(in, c, m, same_digest);

    /* 3. ganzer Inhalt (kleine Dateien sind nach Stufe 2 schon vollständig geprüft) */
    HashJob full = {.in = in, .todo = todo, .full = true};
    bool *fresh = g_new0(bool, MAX(m, 1));
    for (int i = 0; i < m; i++) {
        const DfHashInput *f = &in[c[i].file];
        if (f->size <= 2 * EDGE_BYTES) continue;
        c[i].ok = df_db_hash_get(f->path, f->size, f->mtime, c[i].digest);
        if (!c[i].ok) {
            fresh[i] = true;
            todo[full.ntodo++] = &c[i];
        }
    }
    hash_all(&full);
    if (full.ntodo) {
        df_db_begin();
        for (int i = 0; i < m; i++) {
            const DfHashInput *f = &in[c[i].file];
            if (fresh[i] && c[i].ok) df_db_hash_put(f->path, f->size, f->mtime, c[i].digest);
        }
        df_db_commit();
    }
    g_free(fresh);

    int copies = 0;
    if (!df_cancel) {
        g_qsort_with_data(c, m, sizeof *c, cmp_digest, (gpointer)in);
        for (int i = 1; i < m; i++)
            if (same_digest(in, &c[i - 1], &c[i])) {
                first[c[i].file] = first[c[i - 1].file];
                copies++;
            }
    }
    g_free(todo);
    g_free(c);
    return copies;
}
