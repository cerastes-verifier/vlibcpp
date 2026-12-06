#!/usr/bin/env bash
# Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
# SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
#
# Builds the documentation (doc/, Antora) into the playbook's output directory (build/doc for the default playbook).
# Installs the pinned Antora packages first (npm ci).  Fails on any Antora warning (a broken xref, include or
# attribute), and when the vendored UI bundle is not the pinned one.  Runs on Linux and macOS.
#
# Usage: doc/build_antora.sh [PLAYBOOK]
#   PLAYBOOK  an Antora playbook, absolute or relative to the current directory; default doc/vlibcpp-playbook.yml.

set -euo pipefail

DOC="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# The Antora default UI, vendored by cerastes (doc/ui/README.md has its provenance).  Change the zip and this value
# together, and keep them equal to cerastes's doc/ui/antora-ui-default.zip and the UI_BUNDLE_SHA256 of its
# scripts/build_docs.sh.
UI_BUNDLE="$DOC/ui/antora-ui-default.zip"
UI_BUNDLE_SHA256=e0ac81aad26961a9cd3cf9bce692a598eff4a1bd2822ce73c9cdc13a15a1e70d

die() { printf 'build_antora.sh: error: %s\n' "$*" >&2; exit 1; }

case "${1:-}" in
  -h|--help) sed -n '5,10p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
esac
[[ $# -le 1 ]] || die "usage: doc/build_antora.sh [PLAYBOOK]"

PLAYBOOK="${1:-$DOC/vlibcpp-playbook.yml}"
[[ -f "$PLAYBOOK" ]] || die "playbook not found: $PLAYBOOK"
PLAYBOOK="$(cd "$(dirname "$PLAYBOOK")" && pwd)/$(basename "$PLAYBOOK")"

command -v node >/dev/null || die "node is missing (doc/.node-version names the major version CI uses)"
command -v npm >/dev/null || die "npm is missing"

if command -v sha256sum >/dev/null; then
  actual="$(sha256sum "$UI_BUNDLE" 2>/dev/null | awk '{print $1}')"
else
  actual="$(shasum -a 256 "$UI_BUNDLE" 2>/dev/null | awk '{print $1}')"
fi
[[ -n "$actual" ]] || die "vendored UI bundle not found: $UI_BUNDLE"
[[ "$actual" == "$UI_BUNDLE_SHA256" ]] \
  || die "$UI_BUNDLE has SHA-256 $actual, expected $UI_BUNDLE_SHA256 (doc/ui/README.md)"

printf '==> npm ci (doc/)\n'
(cd "$DOC" && npm ci --ignore-scripts --no-audit --no-fund)

# Antora resolves a playbook path that starts with ./ against the playbook's directory, but any other relative path
# against the current directory, so it runs from the playbook's directory.  The extensions the playbook names are
# found through NODE_PATH even when the playbook lives elsewhere.
cd "$(dirname "$PLAYBOOK")"
export NODE_PATH="$DOC/node_modules${NODE_PATH:+:$NODE_PATH}"
printf '==> antora %s\n' "$PLAYBOOK"
# --ui-bundle-url overrides the playbook's ui.bundle.url, so the UI is always the vendored zip whose SHA-256 was
# checked above.
"$DOC/node_modules/.bin/antora" --log-failure-level=warn --ui-bundle-url "$UI_BUNDLE" "$PLAYBOOK"
