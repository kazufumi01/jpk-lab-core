#!/bin/zsh
# jpk-lab-core を製品リポジトリへ同期する: tools/vendor.sh <製品フォルダ>
# 製品側は ThirdParty/jpk-lab-core/src を include パスに入れる（公開ソースのまま単体でビルドできる）。
set -e
CORE="$(cd "$(dirname "$0")/.." && pwd)"; DST="$1/ThirdParty/jpk-lab-core"
[ -d "$1" ] || { echo "製品フォルダがありません: $1"; exit 1; }
mkdir -p "$DST"; rm -rf "$DST/src"; cp -R "$CORE/src" "$DST/src"
v=$(cat "$CORE/VERSION"); h=$(git -C "$CORE" rev-parse --short HEAD 2>/dev/null || echo uncommitted)
printf 'jpk-lab-core %s (%s)\nこのフォルダは jpk-lab-core からの同期です。ここで直接編集しないでください。\n' "$v" "$h" > "$DST/CORE_VERSION.txt"
echo "synced $v ($h) -> $DST"
