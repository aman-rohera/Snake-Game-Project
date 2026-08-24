#!/usr/bin/env bash
#
# check-lab2_3.sh — run this from the root of your fork, on branch lab2_3/design-first,
# before you open the pull request.
#
#   bash lab2_3/check-lab2_3.sh
#
# It checks that your submission is complete and prints the numbers and the commit
# table you need for sections 5 and 6 of lab2_3/REPORT.md. Everything it checks is
# structure, not content — passing it does not mean the work is good, only that a
# marker will be able to find all of it.

set -u

FAILED=0
fail() { printf '[FAIL] %s\n' "$1"; FAILED=1; }
warn() { printf '[warn] %s\n' "$1"; }
ok()   { printf '[ ok ] %s\n' "$1"; }

git rev-parse --git-dir >/dev/null 2>&1 || {
  echo "[FAIL] not inside a git repository — run this from the root of your fork"
  exit 1
}
cd "$(git rev-parse --show-toplevel)" || exit 1

echo "=== 1. branch ==================================================="

BRANCH=$(git rev-parse --abbrev-ref HEAD)
if [ "$BRANCH" = "lab2_3/design-first" ]; then
  ok "on lab2_3/design-first"
else
  warn "you are on '$BRANCH', not 'lab2_3/design-first' — check you meant to be"
fi

BASE=""
for b in main master; do
  if git show-ref --verify --quiet "refs/heads/$b"; then BASE="$b"; break; fi
done
[ -n "$BASE" ] || fail "no local 'main' or 'master' branch to compare against"

echo
echo "=== 2. files ===================================================="

for f in lab2_3/REPORT.md \
         lab2_3/UBIQUITOUS_LANGUAGE.md \
         lab2_3/audits/main.md \
         lab2_3/audits/lab1-head.md; do
  if [ -f "$f" ]; then ok "$f"; else fail "missing: $f"; fi
done

for f in lab2_3/REPORT.md lab2_3/UBIQUITOUS_LANGUAGE.md; do
  [ -f "$f" ] || continue
  git ls-files --error-unmatch "$f" >/dev/null 2>&1 || fail "$f exists but is not committed"
done

echo
echo "=== 3. report structure ========================================="

R=lab2_3/REPORT.md
if [ -f "$R" ]; then
  for n in 1 2 3 4 5 6 7 8; do
    grep -q "^## $n\." "$R" || fail "REPORT.md has no '## $n.' heading — keep all eight, in order"
  done

  BLANKS=$(grep -c '___' "$R" || true)
  if [ "${BLANKS:-0}" -gt 0 ]; then
    fail "REPORT.md still has $BLANKS unfilled '___' placeholders"
  else
    ok "no unfilled placeholders"
  fi

  # section 4 — count table rows that are neither header, separator, nor blank
  ROWS=$(awk '/^## 4\./{s=1;next} /^## 5\./{s=0} s && /^\|/ && !/^\|[- |:]*\|$/ && !/smell reported/ && !/___/ {n++} END{print n+0}' "$R")
  if [ "${ROWS:-0}" -ge 3 ]; then
    ok "section 4 has ${ROWS} rejected candidates (need ≥ 3)"
  else
    fail "section 4 has only ${ROWS} rejected candidates — need at least 3"
  fi
fi

echo
echo "=== 4. commits =================================================="

if [ -n "$BASE" ]; then
  COUNT=$(git log --oneline "$BASE"..HEAD | wc -l | tr -d ' ')
  if [ "${COUNT:-0}" -ge 4 ]; then
    ok "$COUNT commits on this branch (need ≥ 4)"
  else
    fail "only $COUNT commits on this branch — need at least 4 (glossary, smells, refactor, feature)"
  fi

  echo
  echo "--- commit table for REPORT.md section 5 ---"
  git log --reverse --pretty=format:"| %h | %s | %ad |" --date=short "$BASE"..HEAD
  echo
  echo "---"
fi

echo
echo "=== 5. line counts for REPORT.md section 6 ===================="

if [ -n "$BASE" ]; then
  echo
  echo "Run-2 feature commit (HEAD):"
  git diff HEAD~1 HEAD -- '*.cpp' '*.c' '*.h' '*.py' '*.js' '*.ts' '*.go' '*.java' '*.cs' '*.rb' | \
    awk '/^\+[^+]/{ins++} /^-[^-]/{del++} END{print "  lines added:", ins+0, "  lines deleted:", del+0}'

  echo
  echo "Run-2 refactor commit (HEAD~1):"
  git diff HEAD~2 HEAD~1 -- '*.cpp' '*.c' '*.h' '*.py' '*.js' '*.ts' '*.go' '*.java' '*.cs' '*.rb' | \
    awk '/^\+[^+]/{ins++} /^-[^-]/{del++} END{print "  lines added:", ins+0, "  lines deleted:", del+0}'
fi

echo
if [ "$FAILED" -eq 0 ]; then
  echo "=== PASSED — open the PR and fill in the sheet ==="
else
  echo "=== FAILED — fix the items above before opening the PR ==="
  exit 1
fi
