#!/bin/bash
set -e

# Default output file
OUTPUT="out.bfx"
INPUT=""

# Help message
usage() {
    echo "Usage: fxc <input.fx> [-o <output.bfx>]"
    exit 1
}

# Parse arguments
while [[ $# -gt 0 ]]; do
    case $1 in
        -o)
            OUTPUT="$2"
            shift 2
            ;;
        *)
            if [ -z "$INPUT" ]; then
                INPUT="$1"
            else
                echo "Error: Multiple input files not supported."
                usage
            fi
            shift
            ;;
    esac
done

if [ -z "$INPUT" ]; then
    usage
fi

# Get the directory where the binaries are actually located
DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
FRONTEND_BIN="$DIR/flex-frontend"
BACKEND_BIN="$DIR/flex-backend-internal"

# 1. Run Frontend
$FRONTEND_BIN "$INPUT" > /dev/null

# Frontend exports to ast_<filename>_fx.json in current directory
# We need to find it.
FILENAME=$(basename "$INPUT")
# If input is test.fx, output is ast_test_fx.json
# If input is path/to/test.fx, output is ast_test_fx.json
BASENAME=$(echo "$FILENAME" | sed 's/\.fx$//')
GEN_JSON="ast_${BASENAME}_fx.json"

# 2. Run Backend
$BACKEND_BIN "$GEN_JSON" > /dev/null

# 3. Rename result to requested output
if [ -f "out.bfx" ]; then
    if [ "$OUTPUT" != "out.bfx" ]; then
        mv "out.bfx" "$OUTPUT"
    fi
fi

# Cleanup
rm -f "$GEN_JSON"

echo "Compiled $INPUT to $OUTPUT"
