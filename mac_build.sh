#!/bin/bash
set -eu
cd "$(dirname "$0")"
out="${1:-.}"
a="$out/Field Research.app"
mkdir -p "$a/Contents/MacOS" "$a/Contents/Resources"
cat > "$a/Contents/Info.plist" <<'PL'
<?xml version="1.0" encoding="UTF-8"?>
<plist version="1.0"><dict><key>CFBundleIdentifier</key><string>labs.telenda.fieldresearch</string><key>CFBundleName</key><string>Field Research</string><key>CFBundleExecutable</key><string>FieldResearch</string><key>CFBundlePackageType</key><string>APPL</string><key>NSHighResolutionCapable</key><true/></dict></plist>
PL
python3 -c "p=open('dist/field.bin','rb').read();open('$a/Contents/Resources/facts.bin','wb').write(p[:1353064])"
clang -DMAC_FIELD -O2 -fobjc-arc -framework Cocoa research_mac.c research_mac.m -o "$a/Contents/MacOS/FieldResearch"
codesign -s - --force "$a"
"$a/Contents/MacOS/FieldResearch" --check

t=$(mktemp -d)
"$a/Contents/MacOS/FieldResearch" --verify-campaign "$t/probe"
"$a/Contents/MacOS/FieldResearch" --verify-campaign "$t/probe"
rm "$t/probe"
rmdir "$t"
echo 'Second process loaded the campaign correctly'
