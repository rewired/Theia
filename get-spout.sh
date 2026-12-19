#!/usr/bin/env bash
# Optional Windows x64 input and output. An existing SDK zip can be supplied for offline builds.
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p dep
zip=${1:-dep/Spout-2.007.018.zip}
if [[ ! -f "$zip" ]]; then
    [[ $# -eq 0 ]] || { echo "Missing archive: $zip" >&2; exit 1; }
    curl -fL --retry 3 -o "$zip" https://github.com/leadedge/Spout2/releases/download/2.007.018/Spout-SDK-binaries_2-007-018.zip
fi
echo "6b6101ad860b7c42128d715a6d8f2dfdfcc1df2a64dde7c04317c11d059d27ea  $zip" | sha256sum -c -
base=Spout-SDK-binaries/Libs_2-007-018
mkdir -p dep/spout
unzip -p "$zip" "$base/MT/bin/SpoutLibrary.dll" > dep/spout/SpoutLibrary.dll
# MSVC groups the two GetName overloads in reverse order in the DLL vtable.
# Reserve the string overload's slot for MinGW. Load the factory dynamically.
unzip -p "$zip" "$base/include/SpoutLibrary/SpoutLibrary.h" | tr -d '\r' | sed '
    /virtual const char\* GetName()/i\    virtual void unusedGetNameWithPath() = 0;
    /virtual std::string GetName(std::string fullpath)/d
    /extern "C" SPOUTAPI SPOUTHANDLE WINAPI GetSpout/d
' > dep/spout/SpoutLibrary.h
sed -n '/^\/\*/,/^\*\//p' dep/spout/SpoutLibrary.h > dep/spout/LICENSE.txt
grep -q 'Lynn Jarvis' dep/spout/LICENSE.txt
echo "Spout installed. Run make clean and rebuild Theia."
