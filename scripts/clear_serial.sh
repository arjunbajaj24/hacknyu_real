#!/usr/bin/env bash
# clear_serial.sh
# Usage: sudo ./clear_serial.sh [/dev/cu.wchusbserial110]
# Detects processes holding the serial device and kills them (requires sudo).

set -euo pipefail
DEV=${1:-/dev/cu.wchusbserial110}

echo "Checking device: ${DEV}"

PIDS=$(lsof -t "${DEV}" || true)
if [[ -z "$PIDS" ]]; then
  echo "No process currently holds ${DEV}"
  exit 0
fi

echo "Processes holding ${DEV}:"
echo "$PIDS"

read -p "Kill these processes? [y/N] " yn
case "$yn" in
  [Yy]*)
    for pid in $PIDS; do
      echo "Killing PID $pid"
      kill "$pid" || sudo kill -9 "$pid" || true
    done
    echo "Done."
    ;;
  *)
    echo "Aborted by user.";
    exit 1;
    ;;
esac
