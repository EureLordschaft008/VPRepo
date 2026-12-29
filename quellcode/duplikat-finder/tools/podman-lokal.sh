#!/usr/bin/env bash
# Podman, dessen Images, Container und Caches im Projektordner liegen (.tmp/podman) statt im Home-Verzeichnis.
# Nur der flüchtige Laufzeitzustand bleibt im Arbeitsspeicher (XDG_RUNTIME_DIR).
set -euo pipefail
PROJEKT="$(dirname "$(dirname "$(readlink -f "$0")")")"
D="$PROJEKT/.tmp/podman"
mkdir -p "$D"/{speicher,tmp,daten,cache,konfig}
RUN="${XDG_RUNTIME_DIR:?}/podman-$(basename "$PROJEKT" | tr -c 'A-Za-z0-9\n' '-')"
XDG_DATA_HOME="$D/daten" XDG_CACHE_HOME="$D/cache" XDG_CONFIG_HOME="$D/konfig" TMPDIR="$D/tmp" \
  exec podman --root "$D/speicher" --runroot "$RUN" "$@"
