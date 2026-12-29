#!/bin/bash
# Start this in an activated ESP-IDF 5.2.1 shell. This tool never writes a board.
set -eu
cd "$(dirname "$0")"
export IDF_COMPONENT_MANAGER=0 IDF_COMPONENT_CHECK_NEW_VERSION=0 PIP_NO_INDEX=1
export WATCHER_SRC="$PWD/vendor"
mkdir -p private
cp dist/field.bin .
idf.py -DIDF_TARGET=esp32s3 build
cmp build/partition_table/partition-table.bin dist/check-table.bin
mkdir -p rebuilt
cp build/telenda_field.bin build/srmodels/srmodels.bin field.bin dist/kit-art.bin dist/team.bin dist/check-table.bin rebuilt/
(cd rebuilt;shasum -a 256 *.bin >SHA256SUMS)
echo "Rebuilt app, data and model in rebuilt. No flash performed."
