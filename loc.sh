#!/usr/bin/env bash

set -euo pipefail

usage() {
    printf 'Usage: %s [directory]\n' "${0##*/}" >&2
}

if (( $# > 1 )); then
    usage
    exit 2
fi

root=${1:-.}
if [[ ! -d $root ]]; then
    printf 'Error: not a directory: %s\n' "$root" >&2
    exit 2
fi

mapfile -d '' -t files < <(
    find "$root" \
        -type d \( -name .git -o -name build \) -prune -o \
        -type f \( -name '*.cpp' -o -name '*.hpp' \) -print0 |
        sort -z
)

printf 'C++ lines of code\n'
printf 'Root: %s (excluding .git/ and build/)\n\n' "$root"

if (( ${#files[@]} == 0 )); then
    printf 'No .cpp or .hpp files found.\n'
    exit 0
fi

printf '%-52s %9s %9s %15s %9s\n' \
    'File' 'Total' 'Code' 'Comment-only' 'Blank'
printf '%-52s %9s %9s %15s %9s\n' \
    '----------------------------------------------------' \
    '---------' '---------' '---------------' '---------'

total_lines=0
total_code=0
total_comments=0
total_blank=0

for file in "${files[@]}"; do
    counts=$(
        awk '
            {
                total++
                code = 0
                comment = 0

                for (i = 1; i <= length($0); i++) {
                    char = substr($0, i, 1)
                    next_char = substr($0, i + 1, 1)

                    if (state == "block") {
                        comment = 1
                        if (char == "*" && next_char == "/") {
                            state = ""
                            i++
                        }
                        continue
                    }

                    if (state == "string" || state == "char") {
                        code = 1
                        if (char == "\\") {
                            i++
                        } else if ((state == "string" && char == "\"") ||
                                   (state == "char" && char == "\047")) {
                            state = ""
                        }
                        continue
                    }

                    if (char == "/" && next_char == "*") {
                        comment = 1
                        state = "block"
                        i++
                    } else if (char == "/" && next_char == "/") {
                        comment = 1
                        break
                    } else if (char == "\"") {
                        code = 1
                        state = "string"
                    } else if (char == "\047") {
                        code = 1
                        state = "char"
                    } else if (char !~ /[[:space:]]/) {
                        code = 1
                    }
                }

                if (state == "string" || state == "char") {
                    state = ""
                }

                if (code) {
                    code_lines++
                } else if (comment) {
                    comment_lines++
                } else {
                    blank_lines++
                }
            }
            END {
                printf "%d\t%d\t%d\t%d\n", total, code_lines, comment_lines, blank_lines
            }
        ' "$file"
    )
    IFS=$'\t' read -r lines code comments blank <<< "$counts"

    printf '%-52s %9d %9d %15d %9d\n' \
        "$file" "$lines" "$code" "$comments" "$blank"

    total_lines=$((total_lines + lines))
    total_code=$((total_code + code))
    total_comments=$((total_comments + comments))
    total_blank=$((total_blank + blank))
done

printf '%-52s %9s %9s %15s %9s\n' \
    '----------------------------------------------------' \
    '---------' '---------' '---------------' '---------'
printf '%-52s %9d %9d %15d %9d\n' \
    'TOTAL' "$total_lines" "$total_code" "$total_comments" "$total_blank"
printf '\nFiles counted: %d\n' "${#files[@]}"
printf 'Code lines exclude blank lines and comment-only lines; inline comments are counted as code lines.\n'