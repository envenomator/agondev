#!/bin/sh
# Requires curl, python3 and unzip. Run from any directory.
set -eu
cd -P "$(dirname "$0")"
# An explicit platform installs tools for packaging without executing them.
case "${1:-}" in
    "") platform="$(uname -s)_$(uname -m)" ;;
    Linux_x86_64|Linux_aarch64|Darwin_arm64) platform=$1 ;;
    *) echo "Unsupported platform: $1" >&2; exit 1 ;;
esac
if [ -L release ] || [ -L release/bin ]; then
    echo "Refusing to replace tools through a symbolic link." >&2
    exit 1
fi
mkdir -p release
tmp=$(mktemp -d "$PWD/release/.tools.XXXXXXXX")
trap 'if [ ! -e "$tmp/old" ]; then rm -rf "$tmp"; else echo "Previous installation saved in $tmp/old" >&2; fi' EXIT
trap 'exit 1' HUP INT TERM
mkdir "$tmp/bin"

download() {
    repo=$1
    echo "Finding latest $repo for $platform..."
    curl -fsSL --retry 3 "https://api.github.com/repos/envenomator/$repo/releases/latest" -o "$tmp/latest.json"
    url=$(python3 - "$tmp/latest.json" "$2" <<'PY'
import fnmatch, json, sys
with open(sys.argv[1]) as f:
    assets = json.load(f)["assets"]
matches = [a["browser_download_url"] for a in assets
           if fnmatch.fnmatchcase(a["name"], sys.argv[2])]
if len(matches) != 1:
    sys.exit(f"Expected one asset matching {sys.argv[2]}, found {len(matches)}")
print(matches[0])
PY
    )
    echo "Downloading ${url##*/}"
    curl -fsSL --retry 3 "$url" -o "$tmp/$3"
}

download agondev-tools "agondev-tools_${platform}.tar.gz" tools.tar.gz
download binutils-gdb "binutils_${platform}_*.tar.gz" binutils.tar.gz
download llvm-project "ez80-clang_${platform}_*.zip" llvm.zip

# Flatten regular files and resolve tar hard links without extracting other paths.
python3 - "$tmp" <<'PY'
from pathlib import Path, PurePosixPath
import shutil, sys, tarfile
root = Path(sys.argv[1])
for archive in ("tools.tar.gz", "binutils.tar.gz"):
    count = 0
    with tarfile.open(root / archive) as tar:
        for member in tar:
            path = PurePosixPath(member.name)
            if path.name.startswith(".") or "__MACOSX" in path.parts:
                continue
            if archive == "binutils.tar.gz" and path.parent.name != "bin":
                continue
            if not (member.isfile() or member.islnk()):
                continue
            dest = root / "bin" / path.name
            with tar.extractfile(member) as src, dest.open("xb") as out:
                shutil.copyfileobj(src, out)
            dest.chmod(0o755)
            count += 1
    if not count:
        sys.exit(f"No tools found in {archive}")
PY
unzip -qjn "$tmp/llvm.zip" '*/ez80-clang' '*/ez80-link' -d "$tmp/bin"
chmod 755 "$tmp/bin/ez80-clang" "$tmp/bin/ez80-link"

# Replace the entire directory, including hidden files and stale subdirectories.
if [ -d release/bin ]; then mv release/bin "$tmp/old"; fi
if ! mv "$tmp/bin" release/bin; then
    if [ -d "$tmp/old" ]; then mv "$tmp/old" release/bin; fi
    exit 1
fi
rm -rf "$tmp/old"
echo "Installed tools in $PWD/release/bin"
