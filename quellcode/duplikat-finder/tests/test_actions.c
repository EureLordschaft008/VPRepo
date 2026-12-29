/*
 * Duplikat-Finder – Regressionstests der Link-Aktionen und des Suchlaufs
 * ======================================================================
 * Alle Dateien liegen in einem temporären Ordner, der zugleich HOME ist. Der Suchlauf-Test
 * startet duplikat-finder-cli (Pfad in DF_TEST_CLI). Aufruf: make test
 */
#define _GNU_SOURCE
#include <ftw.h>
#include <glib.h>
#include <glib/gstdio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "../src/df_core.h"

#define CONTENT "Inhalt, der erhalten bleiben muss"
#define IMAGE_SIZE 64
#define IMAGE_BLOCK 8
#define BMP_HEADER 54
#define LARGE_SIZE (400 * 1024)

/* 160x160-Graubild als JPEG, base64; Dateien unter ~2 KB liest FFmpeg mit einem anderen Demuxer */
static const char JPEG_BASE64[] =
    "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";

static char *test_dir;
static int dir_count;

/* ---------------------------------------------------------------------------
 * Helfer
 * ------------------------------------------------------------------------- */
static int remove_entry(const char *path, const struct stat *st, int type, struct FTW *ftw)
{
    (void)st, (void)type, (void)ftw;
    return remove(path);
}

/* neuer leerer Ordner je Testlauf */
static char *new_dir(void)
{
    char *name = g_strdup_printf("fall-%d", ++dir_count);
    char *dir = g_build_filename(test_dir, name, NULL);
    g_assert_cmpint(g_mkdir(dir, 0755), ==, 0);
    g_free(name);
    return dir;
}

static char *write_file(const char *dir, const char *name, const char *text)
{
    char *path = g_build_filename(dir, name, NULL);
    g_assert_true(g_file_set_contents(path, text, -1, NULL));
    return path;
}

static void assert_content(const char *path, const char *text)
{
    char *data = NULL;
    g_assert_true(g_file_get_contents(path, &data, NULL, NULL));
    g_assert_cmpstr(data, ==, text);
    g_free(data);
}

static void assert_no_temp_file(const char *dir)
{
    GDir *d = g_dir_open(dir, 0, NULL);
    g_assert_nonnull(d);
    const char *name;
    while ((name = g_dir_read_name(d))) g_assert_null(strstr(name, ".df-link-"));
    g_dir_close(d);
}

static bool same_inode(const char *a, const char *b)
{
    GStatBuf sa, sb;
    return g_stat(a, &sa) == 0 && g_stat(b, &sb) == 0 && sa.st_ino == sb.st_ino &&
           sa.st_dev == sb.st_dev;
}

static bool is_symlink(const char *path)
{
    return g_file_test(path, G_FILE_TEST_IS_SYMLINK);
}

/* Die Aktion muss mit einer Meldung, die wording enthält, ablehnen und nichts verändern */
static void assert_refused(DfAction action, const char *path, const char *target, const char *dir,
                           const char *wording)
{
    char err[256] = "";
    g_assert_false(df_file_action(action, path, target, NULL, err, sizeof err));
    g_assert_nonnull(strstr(err, wording));
    g_assert_false(is_symlink(path));
    assert_content(path, CONTENT);
    assert_no_temp_file(dir);
}

static void assert_replaced(DfAction action, const char *path, const char *target)
{
    char err[256] = "";
    g_assert_true(df_file_action(action, path, target, NULL, err, sizeof err));
    g_assert_cmpstr(err, ==, "");
    if (action == DF_ACT_SYMLINK) g_assert_true(is_symlink(path));
    else g_assert_true(same_inode(path, target));
    assert_content(path, CONTENT);
    assert_content(target, CONTENT);
}

/* ---------------------------------------------------------------------------
 * Link-Aktionen
 * ------------------------------------------------------------------------- */
static void test_same_file_via_dir_link(gconstpointer data)
{
    DfAction action = (DfAction)GPOINTER_TO_INT(data);
    char *dir = new_dir(), *path = write_file(dir, "film.mp4", CONTENT);
    char *linked = g_build_filename(dir, "verlinkt", NULL);
    g_assert_cmpint(symlink(dir, linked), ==, 0);
    char *target = g_build_filename(linked, "film.mp4", NULL);
    assert_refused(action, path, target, dir, "dieselbe Datei");
    char *dotted = g_strconcat(dir, "/./film.mp4", NULL);
    assert_refused(action, path, dotted, dir, "dieselbe Datei");
    g_free(dir);
    g_free(path);
    g_free(linked);
    g_free(target);
    g_free(dotted);
}

static void test_target_links_to_path(gconstpointer data)
{
    DfAction action = (DfAction)GPOINTER_TO_INT(data);
    char *dir = new_dir(), *path = write_file(dir, "film.mp4", CONTENT);
    char *target = g_build_filename(dir, "link.mp4", NULL);
    g_assert_cmpint(symlink(path, target), ==, 0);
    assert_refused(action, path, target, dir, "dieselbe Datei");
    g_free(dir);
    g_free(path);
    g_free(target);
}

static void test_target_missing(gconstpointer data)
{
    DfAction action = (DfAction)GPOINTER_TO_INT(data);
    char *dir = new_dir(), *path = write_file(dir, "film.mp4", CONTENT);
    char *target = g_build_filename(dir, "fehlt.mp4", NULL);
    assert_refused(action, path, target, dir, "fehlt");
    g_free(dir);
    g_free(path);
    g_free(target);
}

/* rename tut nichts, wenn beide Namen schon dieselbe Datei sind */
static void test_two_hardlinks_leave_no_temp_file(void)
{
    char *dir = new_dir(), *path = write_file(dir, "film.mp4", CONTENT);
    char *target = g_build_filename(dir, "zweiter-name.mp4", NULL);
    g_assert_cmpint(link(path, target), ==, 0);
    assert_replaced(DF_ACT_HARDLINK, path, target);
    assert_no_temp_file(dir);
    g_free(dir);
    g_free(path);
    g_free(target);
}

static void test_real_copy_replaced(gconstpointer data)
{
    DfAction action = (DfAction)GPOINTER_TO_INT(data);
    char *dir = new_dir(), *path = write_file(dir, "kopie.mp4", CONTENT);
    char *target = write_file(dir, "film.mp4", CONTENT);
    assert_replaced(action, path, target);
    assert_no_temp_file(dir);
    g_free(dir);
    g_free(path);
    g_free(target);
}

/* Ein Link als Pfad verliert nichts, auch wenn er schon aufs Ziel zeigt */
static void test_link_as_path_replaced(gconstpointer data)
{
    DfAction action = (DfAction)GPOINTER_TO_INT(data);
    char *dir = new_dir(), *other = write_file(dir, "anderes.mp4", "andere Datei");
    char *target = write_file(dir, "film.mp4", CONTENT);
    char *path = g_build_filename(dir, "link.mp4", NULL);
    g_assert_cmpint(symlink(other, path), ==, 0);
    assert_replaced(action, path, target);
    assert_content(other, "andere Datei");
    g_assert_cmpint(g_unlink(path), ==, 0);
    g_assert_cmpint(symlink(target, path), ==, 0);
    assert_replaced(action, path, target);
    assert_no_temp_file(dir);
    g_free(dir);
    g_free(other);
    g_free(target);
    g_free(path);
}

/* ---------------------------------------------------------------------------
 * Suchlauf
 * ------------------------------------------------------------------------- */
static void put32(guint8 *at, guint32 value)
{
    for (int i = 0; i < 4; i++) at[i] = (guint8)(value >> (8 * i));
}

/* BMP aus zufälligen Grauflächen: Der Hilfsprozess liest es, ein einfarbiges Bild zählt nicht */
static void write_image(const char *path, guint32 seed)
{
    guint8 image[BMP_HEADER + IMAGE_SIZE * IMAGE_SIZE * 3] = {'B', 'M'};
    guint8 blocks[IMAGE_SIZE / IMAGE_BLOCK][IMAGE_SIZE / IMAGE_BLOCK];
    put32(image + 2, sizeof image);
    put32(image + 10, BMP_HEADER);
    put32(image + 14, 40);
    put32(image + 18, IMAGE_SIZE);
    put32(image + 22, IMAGE_SIZE);
    image[26] = 1;
    image[28] = 24;
    GRand *rand = g_rand_new_with_seed(seed);
    for (int y = 0; y < IMAGE_SIZE / IMAGE_BLOCK; y++)
        for (int x = 0; x < IMAGE_SIZE / IMAGE_BLOCK; x++)
            blocks[y][x] = (guint8)g_rand_int_range(rand, 0, 256);
    g_rand_free(rand);
    for (int y = 0; y < IMAGE_SIZE; y++)
        for (int x = 0; x < IMAGE_SIZE; x++)
            memset(image + BMP_HEADER + (y * IMAGE_SIZE + x) * 3,
                   blocks[y / IMAGE_BLOCK][x / IMAGE_BLOCK], 3);
    g_assert_true(g_file_set_contents(path, (const char *)image, sizeof image, NULL));
}

/* Das echte Paar zeigt, dass der Lauf überhaupt Duplikate findet */
static void test_scan_symlink_is_no_duplicate(void)
{
    const char *cli = g_getenv("DF_TEST_CLI");
    g_assert_nonnull(cli);
    char *home = new_dir(), *files = new_dir(), *no_programs = new_dir();
    char *app_dir = g_build_filename(home, ".duplikat-finder", NULL);
    g_assert_cmpint(g_mkdir(app_dir, 0755), ==, 0);
    char *ini = g_strdup_printf("[Einstellungen]\nordner=%s;\nfotos=true\n"
                                "symlinks_ueberspringen=false\ncpu_prozesse=1\ngpu_prozesse=0\n"
                                "ruecksicht=false\n", files);
    g_free(write_file(app_dir, "gui.ini", ini));

    char *real = g_build_filename(files, "echt.bmp", NULL);
    char *linked = g_build_filename(files, "link.bmp", NULL);
    char *copy1 = g_build_filename(files, "kopie1.bmp", NULL);
    char *copy2 = g_build_filename(files, "kopie2.bmp", NULL);
    write_image(real, 1);
    g_assert_cmpint(symlink(real, linked), ==, 0);
    write_image(copy1, 2);
    write_image(copy2, 2);

    /* ein leerer PATH, damit --zeitplan keine Desktop-Meldung per notify-send schickt */
    char *cache = g_build_filename(home, ".cache", NULL);
    char *env_home = g_strconcat("HOME=", home, NULL);
    char *env_cache = g_strconcat("XDG_CACHE_HOME=", cache, NULL);
    char *env_path = g_strconcat("PATH=", no_programs, NULL);
    char *argv[] = {(char *)cli, "--zeitplan", NULL};
    char *envp[] = {env_home, env_cache, env_path, "LC_ALL=C", NULL};
    char *out = NULL, *messages = NULL;
    int status = -1;
    GError *error = NULL;
    g_assert_true(g_spawn_sync(files, argv, envp, G_SPAWN_DEFAULT, NULL, NULL, &out, &messages,
                               &status, &error));
    g_assert_no_error(error);
    g_test_message("%s%s", out, messages);
    g_assert_true(g_spawn_check_wait_status(status, NULL));
    g_assert_nonnull(strstr(out, "1 Gruppen, 1 Duplikate"));

    char *result_path = g_build_filename(app_dir, "geplantes-ergebnis.json", NULL), *result = NULL;
    g_assert_true(g_file_get_contents(result_path, &result, NULL, NULL));
    g_assert_nonnull(strstr(result, "kopie1.bmp"));
    g_assert_nonnull(strstr(result, "kopie2.bmp"));
    g_assert_null(strstr(result, "link.bmp"));

    g_free(home);
    g_free(files);
    g_free(no_programs);
    g_free(app_dir);
    g_free(ini);
    g_free(real);
    g_free(linked);
    g_free(copy1);
    g_free(copy2);
    g_free(cache);
    g_free(env_home);
    g_free(env_cache);
    g_free(env_path);
    g_free(out);
    g_free(messages);
    g_free(result_path);
    g_free(result);
}

/* Suchlauf über den Ordner mit Bildern -> Ergebnis-Datei (frei mit g_free) */
static char *scan_images(const char *files, const char *expected)
{
    const char *cli = g_getenv("DF_TEST_CLI");
    g_assert_nonnull(cli);
    char *home = new_dir(), *no_programs = new_dir();
    char *app_dir = g_build_filename(home, ".duplikat-finder", NULL);
    g_assert_cmpint(g_mkdir(app_dir, 0755), ==, 0);
    char *ini = g_strdup_printf("[Einstellungen]\nordner=%s;\nfotos=true\ncpu_prozesse=1\n"
                                "gpu_prozesse=0\nruecksicht=false\n", files);
    g_free(write_file(app_dir, "gui.ini", ini));
    char *env_home = g_strconcat("HOME=", home, NULL);
    char *env_cache = g_strconcat("XDG_CACHE_HOME=", home, "/.cache", NULL);
    char *env_path = g_strconcat("PATH=", no_programs, NULL);
    char *argv[] = {(char *)cli, "--zeitplan", NULL};
    char *envp[] = {env_home, env_cache, env_path, "LC_ALL=C", NULL};
    char *out = NULL, *messages = NULL, *result = NULL;
    int status = -1;
    GError *error = NULL;
    g_assert_true(g_spawn_sync(files, argv, envp, G_SPAWN_DEFAULT, NULL, NULL, &out, &messages,
                               &status, &error));
    g_assert_no_error(error);
    g_test_message("%s%s", out, messages);
    g_assert_true(g_spawn_check_wait_status(status, NULL));
    g_assert_nonnull(strstr(out, expected));
    char *result_path = g_build_filename(app_dir, "geplantes-ergebnis.json", NULL);
    g_assert_true(g_file_get_contents(result_path, &result, NULL, NULL));
    g_free(result_path);
    g_free(home);
    g_free(no_programs);
    g_free(app_dir);
    g_free(ini);
    g_free(env_home);
    g_free(env_cache);
    g_free(env_path);
    g_free(out);
    g_free(messages);
    return result;
}

static void write_bytes(const char *dir, const char *name, const void *data, size_t size)
{
    char *path = g_build_filename(dir, name, NULL);
    g_assert_true(g_file_set_contents(path, data, (gssize)size, NULL));
    g_free(path);
}

/* Die angehängten Bytes machen die Dateien verschieden: Treffer nur über den Bildvergleich */
static void test_scan_jpeg(void)
{
    char *files = new_dir();
    gsize n = 0;
    guchar *jpeg = g_base64_decode(JPEG_BASE64, &n);
    guchar *longer = g_malloc0(n + 16);
    memcpy(longer, jpeg, n);
    write_bytes(files, "foto.jpg", jpeg, n);
    write_bytes(files, "foto-kopie.jpeg", longer, n + 16);
    char *result = scan_images(files, "1 Gruppen, 1 Duplikate");
    g_assert_nonnull(strstr(result, "foto.jpg"));
    g_assert_nonnull(strstr(result, "foto-kopie.jpeg"));
    g_free(result);
    g_free(longer);
    g_free(jpeg);
    g_free(files);
}

/* Nicht dekodierbare Kopien bilden Gruppen; gleiche Größe oder gleiche Ränder reichen nicht */
static void test_scan_identical_files(void)
{
    char *files = new_dir();
    write_bytes(files, "klein.heic", CONTENT, strlen(CONTENT));
    write_bytes(files, "klein-kopie.heic", CONTENT, strlen(CONTENT));
    char *other = g_strdup(CONTENT);
    other[0] = 'X';
    write_bytes(files, "gleich-gross.heic", other, strlen(other));
    char *large = g_malloc0(LARGE_SIZE);
    write_bytes(files, "gross.heic", large, LARGE_SIZE);
    write_bytes(files, "gross-kopie.heic", large, LARGE_SIZE);
    large[LARGE_SIZE / 2] = 1;
    write_bytes(files, "mitte-anders.heic", large, LARGE_SIZE);
    char *result = scan_images(files, "2 Gruppen, 2 Duplikate");
    g_assert_nonnull(strstr(result, "klein-kopie.heic"));
    g_assert_nonnull(strstr(result, "gross-kopie.heic"));
    g_assert_null(strstr(result, "gleich-gross.heic"));
    g_assert_null(strstr(result, "mitte-anders.heic"));
    g_free(result);
    g_free(large);
    g_free(other);
    g_free(files);
}

static void add_for_both_links(const char *name, GTestDataFunc test)
{
    char *symbolic = g_strconcat("/symlink/", name, NULL);
    char *hard = g_strconcat("/hardlink/", name, NULL);
    g_test_add_data_func(symbolic, GINT_TO_POINTER(DF_ACT_SYMLINK), test);
    g_test_add_data_func(hard, GINT_TO_POINTER(DF_ACT_HARDLINK), test);
    g_free(symbolic);
    g_free(hard);
}

int main(int argc, char **argv)
{
    GError *error = NULL;
    test_dir = g_dir_make_tmp("duplikat-test-XXXXXX", &error);
    g_assert_no_error(error);
    /* vor dem ersten Zugriff setzen: GLib merkt sich den Wert */
    g_setenv("HOME", test_dir, TRUE);
    g_setenv("XDG_CACHE_HOME", test_dir, TRUE);
    g_assert_cmpint(g_chdir(test_dir), ==, 0);
    g_test_init(&argc, &argv, NULL);
    g_test_set_nonfatal_assertions();
    df_init();
    add_for_both_links("gleiche-datei-ueber-ordnerlink", test_same_file_via_dir_link);
    add_for_both_links("ziel-ist-link-auf-pfad", test_target_links_to_path);
    add_for_both_links("ziel-fehlt", test_target_missing);
    g_test_add_func("/hardlink/zwei-namen-ohne-reste", test_two_hardlinks_leave_no_temp_file);
    add_for_both_links("echte-kopie-wird-ersetzt", test_real_copy_replaced);
    add_for_both_links("link-als-pfad-wird-ersetzt", test_link_as_path_replaced);
    g_test_add_func("/suchlauf/symlink-kein-duplikat", test_scan_symlink_is_no_duplicate);
    g_test_add_func("/suchlauf/jpeg-duplikate", test_scan_jpeg);
    g_test_add_func("/suchlauf/identische-dateien", test_scan_identical_files);
    int result = g_test_run();
    df_shutdown();
    if (g_chdir("/") == 0) nftw(test_dir, remove_entry, 16, FTW_DEPTH | FTW_PHYS);
    g_free(test_dir);
    return result;
}
