#!/bin/bash
# cutover.sh: bring the 91923 branch up to the main tip
P=/home/claude/work311/port; export IBLIS_2R_SETTINGS=/home/claude/work311/settings.json
cd /home/claude/iblis-dev && git fetch -q && git checkout -q --detach origin/main
cd /home/claude/iblis-nw && git checkout -q -- . 2>/dev/null
# start from main's own files, then port over them
(cd /home/claude/iblis-dev && git archive HEAD tools docs contrib build names.csv AGENTS.md README.md CONTRIBUTING.md get-started.sh Get-Started.cmd) | tar x -C /home/claude/iblis-nw
git -C /home/claude/iblis-nw ls-files tools contrib | grep -E '14[0-2][0-9A-Fa-f]{6}' | xargs -d '\n' rm -f --
cp $P/config.json build/config.json
python3 $P/port.py /home/claude/iblis-dev /home/claude/iblis-nw; rm -f build/imports.json
python3 - <<'X'
import re
p='tools/common.py'; s=open(p).read(); s=s.replace("SETTINGS = os.path.expanduser('~/.iblis-2r.json')","SETTINGS = os.environ.get('IBLIS_2R_SETTINGS') or os.path.expanduser('~/.iblis-2r.json')"); open(p,'w').write(s)
X
python3 $P/finalize.py apply
python3 tools/survey.py --no-stubs | tail -1
python3 $P/finalize.py leftovers $P/full.txt $P/f1.txt $P/s1.txt $P/f2.txt $P/s2.txt
python3 $P/docs.py; python3 tools/survey.py --no-stubs | tail -1; python3 tools/callgraph.py | tail -1; python3 tools/family.py --write | tail -1; python3 tools/datadefs.py | head -1
python3 tools/consistency.py --build | tail -2
