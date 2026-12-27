# debugdraft: drafts of Release functions from Iblis-2R-Debug's solved sources (2r-w4zu, 2026-12-27)

`pairs.tsv` pairs 23,000 Release functions with their Debug twin. "guess" lines are not checked: read both functions first.

The scripts turn the Debug source of a function and of everything the Release build inlined into it into one unit, and climb from there:

- `run.py`, `gen.py`: write and compile the draft. A callee stays a call when the Release function calls its twin; every other one is inlined.
- `judge.py`, `offs.py`: compare the code of a draft with the image, name what a call or a global has to be, find moved members and constants.
- `clb.py res.json out.jsonl lo hi maxsize secs`: which callees stay calls, then small rewrites (`dmut.py`, `contrib/automut.py`). Of the 67 best drafts tried first, 14 ended EQUAL.
- `near.py`: compares with `tools/match.py`, adds the address markers it asks for.
- `argset.py`: which argument slots the image's call sites set, per callee.
- `best.py`, `go.sh`, `clb.py`, `subc.sh`: the round: best draft per function, compare the near ones, climb from the rest, submit what is EQUAL.
- `p7.py`, `p8mk.py`: test other links between a Debug callee and the image by redrafting its users. Results: `p6.json`, `p8.json`.
- `ofv.py`, `ofix.py`: vote on moved members over all drafts, write helpers with the new offsets into `hfix/`.
- `astest.py`: which asserts inside helpers are gone in Release (`nas.json`); `nohalt.json` lists open functions with no halt at all.
- `w4.py`, `clean.py`: unused locals and other leftovers of the Debug source.
- `sub.py CHAT VA...`: tidy, clean, check, claim and submit from `fin/`.
- `known.py`, `leak.py`: put the matched source of a callee into the draft (same as `contrib/known.py`, which stands alone). `run.py` does it for T + 80000 (callees whose registers the function relies on) and T + 160000 (every small matched callee). `known_callees.tsv` lists the calls for all open functions.
- `uni.py`: one symbol for a global that several helpers declare. `flat.py`: moves callees with dropped stack arguments out of the namespaces. `cls.py res lo`: what still differs in the near drafts, by kind.
- `cgen.py`, `ct.py`, `cfin.py`, `clist.json`: the same drafts for C library units (FreeType, zlib, PCRE, curl, libvpx): the library text stays as it is and inlined callees go in front as `static __forceinline`.
- `p9c.py`, `p9t.py`: likely Debug twins of functions with no pair, and drafts from each of them.
- `refused.py FILE...`: lists source forms the owner refuses. Run it before submit.py.

The paths at the top of the files are of the chat that wrote them (`/home/claude/s/rfd`): change them first. They also need `ev2.pkl` (ev2.py) and the maps conf.py writes.
