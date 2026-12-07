#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-only
# Serve the local FM-1 simulator (web-sim/, based on fm1-emu by Joakim Eriksson, MIT) with the newest Sillage package built in build/.
set -e
cd "$(dirname "$0")"
FW=$(ls -t build/sillage-*.fwsc 2>/dev/null | head -n 1 || true)
if [ -n "$FW" ]; then
    cp "$FW" web-sim/sillage-current.fwsc
    VER=${FW##*/sillage-}
    VER=${VER%.fwsc}
else
    VER="no build yet"
    echo "No build/sillage-*.fwsc yet; run ./build.sh --release 1.6.0 first (the simulator will use the last package)."
fi
PORT="${1:-8765}"
echo "Sillage ${VER} FM-1 Simulator -> http://localhost:${PORT}/?fw=sillage"
exec python3 -m http.server "$PORT" --bind 127.0.0.1 -d web-sim
