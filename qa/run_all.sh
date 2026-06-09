#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT_DIR"

gcc -std=c11 -O2 -Wall -Wextra -pedantic input.c student.c course.c enrollment.c score.c menu.c -o course_system

total=0
passed=0

run_case() {
  local case_name="$1"
  local case_file="qa/cases/${case_name}.txt"
  local expected_file="qa/expected/${case_name}.txt"
  local output_file
  local ok=1

  total=$((total + 1))
  output_file="$(mktemp)"

  ./course_system < "$case_file" > "$output_file" 2>&1 || true

  while IFS= read -r expected_line || [[ -n "$expected_line" ]]; do
    [[ -z "$expected_line" ]] && continue
    if ! grep -Fq "$expected_line" "$output_file"; then
      echo "[失败] ${case_name} 缺少输出: ${expected_line}"
      ok=0
    fi
  done < "$expected_file"

  if [[ "$ok" -eq 1 ]]; then
    echo "[通过] ${case_name}"
    passed=$((passed + 1))
  else
    echo "[调试输出] ${case_name}"
    cat "$output_file"
  fi

  rm -f "$output_file"
}

run_case "case1"
run_case "case2"
run_case "case3"
run_case "case4_cancel_paths"
run_case "case5_multi_search"
run_case "case6_field_constraints"

echo "----------------------------------------"
echo "测试通过: ${passed}/${total}"

if [[ "$passed" -ne "$total" ]]; then
  exit 1
fi

echo "所有自动化测试通过。"
