#!/usr/bin/env bash
# Import the exact public rusEFI baseline without replacing Bricked files.
# Requires Git, Python 3, and network access. Stages changes; never pushes.
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"
[[ -z "$(git status --porcelain)" ]] || { echo 'Start with a clean checkout.' >&2; exit 1; }
pin=55ea77163faa065711d3ff8e4772213676cc0a52
git fetch --no-tags https://github.com/rusefi/rusefi.git "$pin"
[[ "$(git rev-parse FETCH_HEAD)" == "$pin" ]]
export BRICK_UPSTREAM="$pin"
python3 - <<'PY'
import os, subprocess
pin = os.environ['BRICK_UPSTREAM']
run = lambda *args: subprocess.check_output(['git', *args])
root = {'firmware','java_tools','java_console','gradle','bin','misc','unit_tests','simulator','docs'}
files = {'.gitmodules','.gitattributes','.clang-format','.editorconfig','build.gradle','dependencies.gradle','settings.gradle','gradle.properties','gradlew','gradlew.bat','license.txt'}
tracked = set(run('ls-files','-z').split(b'\0'))
chosen = []
for name in run('ls-tree','-r','--name-only','-z',pin).split(b'\0'):
    if not name or name in tracked:
        continue
    s = name.decode('utf-8')
    parts = s.split('/')
    if parts[0] not in root and s not in files:
        continue
    if s.startswith('firmware/config/boards/') and len(parts)>4 and parts[3] not in {'shared'}:
        continue
    if s in {'firmware/config/boards/STM32F407VET6_Black.bat','firmware/config/boards/STM32F407VET6_Mini.bat'}:
        continue
    if s.startswith(('firmware/development/','firmware/ext/rusefi-gha/')) or s == 'firmware/ext/rusefi-gha':
        continue
    chosen.append(name)
if not chosen:
    raise SystemExit('No upstream paths to import.')
subprocess.run(['git','--literal-pathspecs','restore','--overlay','--source='+pin,'--staged','--worktree','--pathspec-from-file=-','--pathspec-file-nul'],input=b'\0'.join(chosen)+b'\0',check=True)
# Retain only submodule declarations whose gitlinks were actually imported.
index = run('ls-files','--stage','-z')
links = {record.split(b'\t',1)[1].decode() for record in index.split(b'\0') if record.startswith(b'160000 ')}
for row in run('config','-f','.gitmodules','--get-regexp',r'^submodule\..*\.path$').decode().splitlines():
    key, value = row.split(None,1)
    if value not in links:
        subprocess.run(['git','config','-f','.gitmodules','--remove-section',key.rsplit('.',1)[0]],check=True)
# Reject legacy default target rather than silently building an upstream board.
f = 'firmware/Makefile'
with open(f,encoding='utf-8') as fh:
    source=fh.read()
guard='''# Bricked TC17 board gate: no upstream default or unapproved board.
ifeq ($(filter $(SHORT_BOARD_NAME),edc17cp14_brick msd80_brick msd81_brick),)
$(error Select an explicit Bricked TC17 SHORT_BOARD_NAME)
endif
ifneq ($(SHORT_BOARD_NAME),$(notdir $(BOARD_DIR)))
$(error BOARD_DIR must match SHORT_BOARD_NAME)
endif
ifeq ($(wildcard $(BOARD_DIR)/board.mk),)
$(error Selected Bricked board is not implemented yet)
endif

'''
with open(f,'w',encoding='utf-8',newline='\n') as fh:
    fh.write(guard+source)
subprocess.run(['git','add','.gitmodules',f],check=True)
print(f'Staged {len(chosen)} upstream paths. No TC17 firmware build is implied.')
PY
git diff --cached --stat
echo 'Review staged changes, commit, then push explicitly. Initialize retained dependencies with git submodule update --init --recursive.'
