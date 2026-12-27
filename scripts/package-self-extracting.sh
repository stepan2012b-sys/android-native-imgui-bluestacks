#!/usr/bin/env bash
set -euo pipefail

if [[ $# -ne 2 ]]; then
    echo "Usage: $0 <android-native-imgui ELF> <output .sh>" >&2
    exit 2
fi

elf_path=$1
output_path=$2

if [[ ! -f "$elf_path" ]]; then
    echo "ELF does not exist: $elf_path" >&2
    exit 1
fi
if [[ "$elf_path" -ef "$output_path" ]]; then
    echo "Input ELF and output script must be different files" >&2
    exit 1
fi
if ! command -v base64 >/dev/null 2>&1 || ! command -v sha256sum >/dev/null 2>&1; then
    echo "base64 and sha256sum are required to create the self-extracting script" >&2
    exit 1
fi

mkdir -p "$(dirname "$output_path")"
output_tmp="$(mktemp "${output_path}.tmp.XXXXXX")"
trap 'rm -f "$output_tmp"' EXIT
expected_sha256="$(sha256sum "$elf_path")"
expected_sha256="${expected_sha256%% *}"

{
    cat <<'SCRIPT_HEADER'
#!/system/bin/sh
set -eu

ELF_PATH=/data/local/tmp/android-native-imgui
EXPECTED_SHA256=__EXPECTED_SHA256__

if [ "$(id -u)" != 0 ]; then
    echo "Error: root is required. Run this script from a root shell." >&2
    exit 1
fi

if ! command -v base64 >/dev/null 2>&1; then
    echo "Error: base64 is not available on this Android system." >&2
    exit 1
fi

if command -v sha256sum >/dev/null 2>&1; then
    sha256_file() {
        sha256sum "$1"
    }
elif command -v toybox >/dev/null 2>&1; then
    sha256_file() {
        toybox sha256sum "$1"
    }
else
    echo "Error: sha256sum is not available on this Android system." >&2
    exit 1
fi

mkdir -p /data/local/tmp
umask 077
tmp_path="${ELF_PATH}.tmp.$$"
trap 'rm -f "$tmp_path"' 0
trap 'exit 1' HUP INT TERM

base64 -d > "$tmp_path" <<'ANI_ELF_PAYLOAD'
SCRIPT_HEADER
    base64 "$elf_path"
    cat <<'SCRIPT_FOOTER'
ANI_ELF_PAYLOAD

actual_sha256="$(sha256_file "$tmp_path")"
actual_sha256="${actual_sha256%% *}"
if [ "$actual_sha256" != "$EXPECTED_SHA256" ]; then
    echo "Error: extracted ELF SHA-256 mismatch." >&2
    exit 1
fi

mv -f "$tmp_path" "$ELF_PATH"
chmod 755 "$ELF_PATH"
exec "$ELF_PATH" "$@"
SCRIPT_FOOTER
} > "$output_tmp"

sed "s/__EXPECTED_SHA256__/${expected_sha256}/" "$output_tmp" > "${output_tmp}.resolved"
mv "${output_tmp}.resolved" "$output_tmp"
chmod 0755 "$output_tmp"
mv -f "$output_tmp" "$output_path"
trap - EXIT
