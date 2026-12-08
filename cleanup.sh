#!/usr/bin/env bash
set -euo pipefail

ROOT="$(git rev-parse --show-toplevel)"
SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT"

if [[ -n "$(git status --porcelain)" ]]; then
  echo "Ошибка: сначала сохраните или уберите незакоммиченные изменения." >&2
  exit 1
fi
if [[ "$(git branch --show-current)" == "main" ]]; then
  echo "Ошибка: создайте рабочую ветку (например, chore/repository-cleanup)." >&2
  exit 1
fi
if [[ ! -f Lab_1/CMakeLists.txt || ! -d Lab_1/include || ! -d Lab_1/source ]]; then
  echo "Ошибка: текущая структура репозитория отличается от проверенной." >&2
  exit 1
fi

# Only reorganize tracked files; do not modify game logic.
git mv Lab_1/CMakeLists.txt CMakeLists.txt
git mv Lab_1/include include
git mv Lab_1/source source

mkdir -p docs/reports docs/templates docs/diagrams docs/requirements docs/archive

git mv 'Lab_1/5344_БИРЮКОВ_МИХАИЛ_ЛР1.docx' docs/reports/
git mv 'Lab_1/ШАБЛОН_ЛР_МОЭВМ.docx' docs/templates/
git mv 'Lab_1/ШАБЛОН_ЛР_МОЭВМ (Копия).docx' docs/templates/
git mv Lab_1/FinalDiagram.drawio.svg docs/diagrams/
git mv Lab_1/FinalDiagram.png docs/diagrams/
git mv 'Лабораторные работы.pdf' docs/requirements/

# Keep old drafts and combined source snapshots for now, out of the main source tree.
git mv Lab_1/drafts docs/archive/drafts
git mv Lab_1/all_code.txt docs/archive/all_code.txt

cp "$SCRIPT_DIR/README.md" "$ROOT/README.md"
cp "$SCRIPT_DIR/.gitignore" "$ROOT/.gitignore"

# Remove tracked IDE-specific files from Git only; leave their local copies.
if git ls-files --error-unmatch .vscode/settings.json >/dev/null 2>&1; then
  git rm -r --cached -- .vscode
fi

echo '--- Changes ---'
git status --short
echo
printf 'Next: cmake -S . -B /tmp/robot-battle-clean -DCMAKE_BUILD_TYPE=Debug\n'
printf '      cmake --build /tmp/robot-battle-clean --parallel\n'
printf 'No commit or push was performed.\n'
