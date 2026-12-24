#!/usr/bin/env bash
# Tier 2 restart script for Oracle Cloud (OCI) Ubuntu VM
# Usage: ALLOWED_ORIGIN=http://<TIER1_PUBLIC_IP> ./restart.sh
set -e
pkill -f looproom_server || true
mkdir -p data
nohup ./build/looproom_server > server.log 2>&1 &
echo "LoopRoom server restarted (PID $!). Logs: server.log"
