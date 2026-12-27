# debugdraft: drafts of Release functions from Iblis-2R-Debug's solved sources (2r-w4zu, 2026-12-27)

`pairs.tsv` pairs 23,000 Release functions with their Debug twin. "guess" lines are not checked: read both functions first.

The scripts turn the Debug source of a function and of everything the Release build inlined into it into one unit, and climb from there:

- `run.py`, `gen.py`: write and compile the draft. A callee stays a call when the Release function calls its twin; every other one is inlined.
- `judge.py`, `offs.py`: compare the code of a draft with the image, name what a call or a global has to be, find moved members and constants.
- `clb.py res.json out.jsonl lo hi maxsize secs`: which callees stay calls, then small rewrites (`dmut.py`, `contrib/automut.py`). Of the 67 best drafts tried first, 14 ended EQUAL.
- `near.py`: compares with `tools/match.py`, adds the address markers it asks for.
- `argset.py`: which argument slots the image's call sites set, per callee.
- `refused.py FILE...`: lists source forms the owner refuses. Run it before submit.py.

The paths at the top of the files are of the chat that wrote them (`/home/claude/s/rfd`): change them first. They also need `ev2.pkl` (ev2.py) and the maps conf.py writes.
