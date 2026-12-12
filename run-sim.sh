#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-only
# Serve the local FM-1 simulator (web-sim/, based on fm1-emu by Joakim Eriksson, MIT) with the newest Sillon package built in build/.
set -e
cd "$(dirname "$0")"
FW=$(ls -t build/sillon-*.fwsc 2>/dev/null | head -n 1 || true)
if [ -n "$FW" ]; then
    cp "$FW" web-sim/sillon-current.fwsc
    VER=${FW##*/sillon-}
    VER=${VER%.fwsc}
else
    VER="no build yet"
    echo "No build/sillon-*.fwsc yet; run ./build.sh --release 2.0.3 first (the simulator will use the last package)."
fi
PORT="${1:-8765}"
echo "Sillon ${VER} FM-1 Simulator -> http://localhost:${PORT}/?fw=sillon"
exec python3 -m http.server "$PORT" --bind 127.0.0.1 -d web-sim
