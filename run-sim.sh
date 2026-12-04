#!/usr/bin/env bash
set -e
cd "$(dirname "$0")"
if [ -f build/sillage-1.5.1.fwsc ]; then
    cp build/sillage-1.5.1.fwsc web-sim/sillage-1.5.1.fwsc
fi
PORT="${1:-8765}"
echo "Sillage v1.5.1 FM-1 Simulator -> http://localhost:${PORT}/?fw=sillage"
exec python3 -m http.server "$PORT" --bind 127.0.0.1 -d web-sim
