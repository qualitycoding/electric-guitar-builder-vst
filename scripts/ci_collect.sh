#!/bin/sh
# Collects what a CI job built and ran into ci-out/ for upload: the contract and demo binaries, the suite log written
# by the suite step, a build-info file and SHA-256 sums. POSIX sh (also runs in the alpine container).
# Usage: sh scripts/ci_collect.sh <platform-name>
set -eu
platform="${1:?platform name}"
out=ci-out
mkdir -p "$out"
for f in build/egb_contract build/egb_demo build/Release/egb_contract.exe build/Release/egb_demo.exe; do
  if [ -f "$f" ]; then cp "$f" "$out/"; fi
done
{
  echo "platform: $platform"
  echo "commit: ${GITHUB_SHA:-unknown}"
  echo "run: ${GITHUB_RUN_ID:-unknown} attempt ${GITHUB_RUN_ATTEMPT:-1}"
  echo "runner: $(uname -srm)"
  echo "cmake: $(cmake --version | head -n 1)"
  cxx="${CXX:-c++}"
  echo "compiler: $cxx: $($cxx --version 2>&1 | head -n 1)"
} > "$out/build-info.txt"
cd "$out"
if command -v sha256sum >/dev/null 2>&1; then sha256sum ./* > SHA256SUMS; else shasum -a 256 ./* > SHA256SUMS; fi
ls -l
