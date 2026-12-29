#!/usr/bin/env bash
# Baut den Hilfsprozess für FFmpeg 8 (Ubuntu 26.04 / Mint 27) in einem Wegwerf-Container.
# Ergebnis: build/ffmpeg8/duplikat-finder-worker-ffmpeg8, danach „make deb“.
set -euo pipefail
cd "$(dirname "$(readlink -f "$0")")/.."
# Podman nur mit Speicher im Projektordner (tools/podman-lokal.sh)
CONTAINER="${CONTAINER:-$(command -v podman >/dev/null && echo "$PWD/tools/podman-lokal.sh" || command -v docker)}"
# Docker läuft als root: die Ergebnisse gehören danach wieder dem Aufrufer
OWNER=""
case "$CONTAINER" in *docker) OWNER="$(id -u):$(id -g)" ;; esac
mkdir -p build/ffmpeg8
"$CONTAINER" run --rm -e OWNER="$OWNER" -v "$PWD:/src" -w /src docker.io/library/ubuntu:26.04 bash -euc '
  export DEBIAN_FRONTEND=noninteractive
  apt-get update -qq
  apt-get install -y -qq --no-install-recommends build-essential pkg-config libglib2.0-dev libsqlite3-dev \
    libavcodec-dev libavformat-dev libavutil-dev libswscale-dev libswresample-dev libchromaprint-dev >/dev/null
  make worker-ffmpeg8
  if [ -n "$OWNER" ]; then chown -R "$OWNER" build/ffmpeg8; fi
'
