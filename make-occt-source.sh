#!/usr/bin/env bash
# Create vendor/OCCT-8.0.1-headless.tar.gz from the upstream OCCT 8.0.1 archive.
# It is the complete upstream source without the tests folder (test scripts only).
# Usage (Linux, GNU tar): bash make-occt-source.sh OCCT-8.0.1.tar.gz
set -euo pipefail
upstream=$1
echo "0d6913eae4bcc09a3653ceced6dda1aec11c35a1513d4c06762c9b002092c68a  $upstream" | sha256sum -c -
work=$(mktemp -d)
trap 'rm -r "$work"' EXIT
tar -xzf "$upstream" -C "$work" --exclude=OCCT-8_0_1/tests

# Reproducible archive: sorted names, fixed owner and time, no gzip timestamp.
mkdir -p vendor
tar --sort=name --mtime=2025-01-01 --owner=0 --group=0 --numeric-owner \
    -C "$work" -cf - OCCT-8_0_1 | gzip -n -9 > vendor/OCCT-8.0.1-headless.tar.gz
sha256sum vendor/OCCT-8.0.1-headless.tar.gz
