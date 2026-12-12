#!/bin/zsh
# 製品側のコピーが正本と同じか確かめる: tools/check.sh <製品フォルダ>...
CORE="$(cd "$(dirname "$0")/.." && pwd)"; rc=0
for p in "$@"; do
  if diff -rq "$CORE/src" "$p/ThirdParty/jpk-lab-core/src" > /dev/null; then echo "OK  $p"; else echo "NG  $p"; diff -rq "$CORE/src" "$p/ThirdParty/jpk-lab-core/src"; rc=1; fi
done
exit $rc
