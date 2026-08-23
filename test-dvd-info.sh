#!/bin/bash

echo "=== KoverArtist DVD-Test ==="

DVD_INFO=$(lsdvd /dev/sr0 2>/dev/null)

if [ $? -ne 0 ] || [ -z "$DVD_INFO" ]; then
    echo "Keine DVD erkannt."
    exit 1
fi

TITLE=$(printf '%s\n' "$DVD_INFO" | sed -n 's/^Disc Title: //p')
MAIN=$(printf '%s\n' "$DVD_INFO" | sed -n 's/^Longest track: //p')

MAIN_INFO=$(printf '%s\n' "$DVD_INFO" | grep "^Title: $MAIN,")

echo "DVD-Titel: $TITLE"
echo "$MAIN_INFO"
echo "-----------------------------"
echo "Haupttitel: $MAIN"
