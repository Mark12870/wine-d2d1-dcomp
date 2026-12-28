#!/bin/bash
# Runs each probe under a Wine build that carries none of the patches in patches/, and fails
# for every probe that finds the failure its patch fixes gone. Run it inside org.gnome.Sdk//50, with
# DISPLAY naming an X server for the probes that draw.
# usage: check.sh <unpatched wine directory> <directory holding the built probes>
set -euo pipefail

wine=$(realpath "$1")/bin/wine
probes=$(realpath "$2")
work=$(mktemp -d)
trap '"$wine" wineserver -k || true; rm -rf "$work"' EXIT
export WINEPREFIX=$work/prefix WINEDEBUG=-all WINEDLLOVERRIDES="mscoree=d;mshtml=d"

"$wine" wineboot --init

stale=0
verdict() {
    echo "$1: $3"
    if [ "$3" = "$2" ]; then
        echo "::error::Wine no longer needs patches/$1; remove it and its PATCHES.md section."
        stale=1
    fi
}

said=$("$wine" "$probes/frame-latency.exe" | tr -d '\r')
verdict dxgi-composition-frame-latency.patch paced "${said%% *}"

said=$("$wine" "$probes/dwrite-transformed-cache.exe" | tr -d '\r')
verdict dwrite-transformed-glyph-cache.patch cached "${said%% *}"

said=$("$wine" "$probes/d2d1-fill-mesh-cache.exe" | tr -d '\r')
verdict d2d1-fill-mesh-cache.patch kept "${said%% *}"

exit $stale
