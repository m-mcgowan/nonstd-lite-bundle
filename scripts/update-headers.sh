#!/usr/bin/env bash
# Update bundled nonstd-lite headers to their latest released versions.
#
# Usage: scripts/update-headers.sh [--check]
#   --check  Only check for updates, don't download

set -euo pipefail
cd "$(dirname "$0")/.."

CHECK_ONLY=false
if [ "${1:-}" = "--check" ]; then
    CHECK_ONLY=true
fi

LIBS=(
    "optional-lite:optional.hpp"
    "string-view-lite:string_view.hpp"
    "variant-lite:variant.hpp"
    "span-lite:span.hpp"
    "expected-lite:expected.hpp"
    "any-lite:any.hpp"
    "byte-lite:byte.hpp"
)

UPDATED=()
CURRENT_VERSIONS=()

for entry in "${LIBS[@]}"; do
    lib="${entry%%:*}"
    header="${entry##*:}"

    # Get latest release tag
    latest=$(git ls-remote --tags "https://github.com/martinmoene/${lib}.git" 2>/dev/null \
        | grep -v '{}' | sed 's/.*refs\/tags\///' | sort -V | tail -1)

    # Get current version from VERSIONS.md
    current=$(grep "$lib" VERSIONS.md | grep -oP '\d+\.\d+\.\d+' || echo "unknown")

    CURRENT_VERSIONS+=("$lib $current")

    if [ "$current" = "${latest#v}" ]; then
        echo "  $lib: $current (up to date)"
    else
        echo "  $lib: $current -> ${latest#v}"
        if [ "$CHECK_ONLY" = false ]; then
            url="https://raw.githubusercontent.com/martinmoene/${lib}/${latest}/include/nonstd/${header}"
            curl -sL "$url" -o "include/nonstd-lite-impl/${header}"
            # Bundle patch: guard nssv_HAVE_STD_HASH so wrapper can disable
            # the hash<> specialization on platforms without std::string (AVR).
            if [ "$lib" = "string-view-lite" ]; then
                python3 - "include/nonstd-lite-impl/${header}" <<'PYEOF'
import sys, re
p = sys.argv[1]
s = open(p).read()
needle = '#define nssv_HAVE_STD_HASH              nssv_CPP11_120'
guarded = '#ifndef nssv_HAVE_STD_HASH\n#define nssv_HAVE_STD_HASH              nssv_CPP11_120\n#endif'
if needle in s and guarded not in s:
    s = s.replace(needle, guarded)
    open(p, 'w').write(s)
PYEOF
            fi
            UPDATED+=("$lib:${latest#v}")
        fi
    fi
done

if [ "$CHECK_ONLY" = true ]; then
    exit 0
fi

if [ ${#UPDATED[@]} -eq 0 ]; then
    echo ""
    echo "All headers are up to date."
    exit 0
fi

echo ""
echo "Updated ${#UPDATED[@]} headers. Updating VERSIONS.md..."

# Rebuild VERSIONS.md
cat > VERSIONS.md << 'EOF'
# Bundled Library Versions

| Library | Version | Source |
|---------|---------|--------|
EOF

for entry in "${LIBS[@]}"; do
    lib="${entry%%:*}"
    # Get version from the updated list or current
    version=""
    for u in "${UPDATED[@]}"; do
        if [ "${u%%:*}" = "$lib" ]; then
            version="${u##*:}"
            break
        fi
    done
    if [ -z "$version" ]; then
        version=$(grep "$lib" <<< "$(printf '%s\n' "${CURRENT_VERSIONS[@]}")" | awk '{print $2}')
    fi
    echo "| ${lib} | ${version} | https://github.com/martinmoene/${lib} |" >> VERSIONS.md
done

echo ""
echo "Updated VERSIONS.md. Review changes and commit."
echo ""
echo "Suggested changelog entry:"
echo ""
for u in "${UPDATED[@]}"; do
    lib="${u%%:*}"
    ver="${u##*:}"
    echo "- Updated ${lib} to ${ver}"
done
