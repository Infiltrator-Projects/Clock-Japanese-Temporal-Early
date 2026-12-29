#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Exercise real dpkg ownership changes without installing on the test host.
set -euo pipefail
cd "$(dirname "$0")/.."
. common/tools/temporal-metadata.sh
portable=$(realpath "$1")
native=$(realpath "$2")
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
root=$work/root
pkg="infiltrator-${repository,,}"
mod="System/Resources/Clocks/$name.so"
pdf="System/Resources/Documentation/$repository.pdf"
version=$(<VERSION)
db=(dpkg --force-not-root --log="$work/dpkg.log" --root="$root")
query=(dpkg-query --admindir "$root/var/lib/dpkg")
legacy=infiltrator-calendar-resources
mkdir -p "$root" "$work/legacy/DEBIAN" "$work/legacy/$(dirname "$mod")"
cat > "$work/legacy/DEBIAN/control" <<CONTROL
Package: $legacy
Version: 1.19.78
Architecture: $(dpkg --print-architecture)
Maintainer: Clock tests <test@localhost.invalid>
Description: isolated test of ownership transfer
CONTROL
echo previous > "$work/legacy/$mod"
echo other > "$work/legacy/System/Resources/Clocks/Other.so"
dpkg-deb --root-owner-group --build "$work/legacy" "$work/legacy.deb"
"${db[@]}" --install "$work/legacy.deb"
for pair in "portable:$portable" "aggressive:$native"; do
    profile=${pair%%:*}
    deb=${pair#*:}
    expected=$version
    [[ $profile == portable ]] || expected+='+native1'
    [[ $(dpkg-deb -f "$deb" Package) == "$pkg" ]]
    [[ $(dpkg-deb -f "$deb" X-Infiltrator-Native-Profile) == "$profile" ]]
    [[ $(dpkg-deb -f "$deb" Version) == "$expected" ]]
    dpkg-deb -e "$deb" "$work/$profile"
    [[ $(find "$work/$profile" -mindepth 1 -printf '%P\n') == control ]]
    "${db[@]}" --install "$deb"
    [[ $("${query[@]}" -W -f='${Status}' "$pkg") == 'install ok installed' ]]
    [[ $("${query[@]}" -W -f='${Version}' "$pkg") == "$expected" ]]
    [[ $("${query[@]}" --search "/$mod") == "$pkg: /$mod" ]]
    [[ $("${query[@]}" --search "/$pdf") == "$pkg: /$pdf" ]]
    cmp docs/GUIDE.pdf "$root/$pdf"
    [[ $(sha256sum "$root/$mod" | cut -d' ' -f1) == "$(dpkg-deb -f "$deb" X-Infiltrator-Resource-SHA256)" ]]
    make --no-print-directory -s verify-installed TEST_MODULE="$root/$mod"
done
other="$root/System/Resources/Clocks/Other.so"
"${db[@]}" --remove "$pkg"
[[ ! -e $root/$mod && ! -e $root/$pdf && $(<"$other") == other ]]
"${db[@]}" --install "$portable"
"${db[@]}" --remove "$legacy"
[[ -f $root/$mod && -f $root/$pdf && ! -e $other ]]
"${db[@]}" --purge "$pkg"
[[ ! -e $root/$mod && ! -e $root/$pdf ]]
echo 'Isolated package ownership, upgrades, removal and purge passed'
