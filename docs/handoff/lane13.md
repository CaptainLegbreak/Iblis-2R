# Lane 13 handoff (chat 2r-l13k), 2026-12-23 09:20 UTC

337 functions submitted in all. Nothing is claimed. Two that came back over field names (0x14048B400, 0x140441AB0) were sent again with the tree's names
and wait for the verifier, as do 0x1404782B0 and 0x140471860. Sources, scripts and generators: `contrib/lane13/` (README there).

## What I was doing: untried skill and AI functions, 0x140440000 to 0x14048FFFF

133 there have never been tried, 75 were released. 0x140453320 (4.6) and 0x140402A40 are written and nearly right (`contrib/lane13/near/`).
Next by size: 140483E10 (325 B), 140460290 (662), 140480940 (666), 1404846F0 (678), 14048B040 (684), 140488A30 (686), 140470C90 (703), 14044F760 (707),
140453050 (709), 140488CE0 (718), 140451500 (723), 140448800 (724). `claim.py --fresh` or `tools/` listings give the rest.

How I write one: disassemble, look up every callee's declaration in solved sources (`scripts/decl.py VA`), copy the shared blocks from
`gen/skill_blocks.py` (tables, status list, seed, roll), write the D2MOO form with small nested inline helpers, then rank variants with `scripts/ev.py`:

    import sys; sys.path.insert(0,'/root/s'); from ev import *
    s = open(base).read()
    A = [[], [(old, new)], [(old, new2)]]          # one list per question, [] = leave as is
    ev('140453320', prod(s, [A, B, C]), 14)        # best goes to work/<VA>/wv.cpp

`fin.sh VA file` then puts in the tree's names and prototypes, `ship.sh VA...` claims, matches and submits (run it in the background).

## Source forms that decided skill functions

- **Try `// iblis: std:c++17` early.** It turned the order of `*pNew = pData[i]` in an inlined push_back (0x140453320). C++14 is the default.
- **`xor ecx,ecx` (image) against `xor cl,cl` (ours)** for a version byte: write the choice in the call itself, `f(!pUnit ? (unsigned char)0 : pUnit->nVersion, n)`.
  A getter with an early return gives `xor cl,cl` (0x1404782B0, 0x140471860). In 0x140471860 the pointer from a call next to it had to come through a small
  inline function, so that it is evaluated after the version.
- **A clamp that keeps 32-bit `cmovl eax,ecx` before a 16-bit store**: write it as the MIN(MAX()) macro does, `(v > a ? v : a) < b ? (v > a ? v : a) : b`.
  Any form with a local or a helper narrows to `cmovl ax,cx` (0x1404782B0).
- **Order of locals in a frame with a cookie**: a struct with a plain `char` array goes above the others, one whose array sits in a union does not. If two such
  objects must stand in a fixed order, make them members of one struct (0x140402A40: arguments and result list).
- `mov byte [x],al` for a zero: set the flag first, before the pointers of the same struct (0x140402A40).
- Nested helpers as D2 has them, not one big one: `STATLIST_FindInList` called twice from the getter, `UNITS_GetWeaponRange` in `SKILLS_GetRange`, `SUNIT_GetTargetUnit`.
- Skill functions take four parameters (game, unit, skill, level) even if the last is unused: it holds the +0x20 home slot.
- Expiry: `const int nLength = Eval(...); int nFrame = pGame->dwGameFrame; nFrame += nLength;` gives `mov r,[170]; add r,eax`. The expire setter sets its flag only
  if the frame is above 0 but always stores the float.
- `if (IsX(...)) { if (HasPet(...)) return 1; return 0; }` instead of `return HasPet(...)`.
- After an inlined `if (p) p->flags |= x;`, a later assert on p lands behind a second copy of the call: the flag setter checks p, it doesn't assert (0x140453320).
- Two unused arguments of 0x1403ACFE0 (its 9th and 10th): pass 0 and 1, the checker takes them out.

## What didn't work

- Functions with "+0x1500 maximum skill level" read twice around a compare: no plain source keeps the second read. Solved ones exist now (0x14048AD80, 0x14048A1B0), read those.
- The unused first argument spilled to its home slot where a local lives later (0x1404739D0, 0x14036AF70). Everything else in 0x1404739D0 is right.
- Random search on allocation differences over about 20 points: 900 variants times 3 or 4 rounds gained nothing on 0x140466400, 0x140440E00, 0x140402A40.

## Near-miss search: how to run it, what is done

Setup is in `contrib/lane13/README.md`. Then:

    cd /root/s/perm; N=900 ./iter.sh <VA> <file without .cpp> 3      # one function, log /root/s/iter_<VA>.out
    nohup python3 farm.py out.jsonl 96 4 mine.txt > farm.log 2>&1 &  # a list; st.py shows the hits, harvest.sh ships them after you read the diffs

Done over all released functions as of Dec 22:
- farm.py at 96 variants on the part NR%9==3 of the list, 480 on the closest of them.
- `noalias` on callees (allnoalias.py, subna.py, minna.py): all 2,816. About 60 came close, five are in, leads in `noalias-leads.txt`.
- unused arguments at 0 (dz.py): all 2,816. One in, 20 closer.
- solved callee body in the unit (ipra.py): the ones within reach, four in.
- swall.sh, all best sources through the tools of Dec 22: 2,700 of 4,257.
On Dec 23 I scored every source in my sandbox. The 105 that beat the released best are in `near/`.
Not done: farm.py's other eight parts beyond what lanes 10 to 18 ran, and anything released after Dec 22 evening.

## On hold

- Oneof message descriptions (0x14119A180, 0x1411CF930, 0x14127B780, 0x14128E080, 0x14129FAA0, 0x14124C140, 0x1411C6390, 0x14141BFE0): equal only with a barrier in an own
  helper, which isn't allowed, and they also need `oneof-statics/pgo.patch`, which nobody has reviewed. 0x141171540 is not written.
- Error blocks in another order, nothing else wrong: 0x14043C980, 0x140435C50. No rule for this in the checker, decided.
- MergeFrom with an element load `[rdx+rbx]` one byte off: 0x1407356B0 0x140735B70 0x140737610 0x1411C79E0 0x141204150 0x141239810 0x14126F7D0 0x14128A660
  0x1413C3A10 0x1413CD0A0 0x1413D4DB0 0x1414122B0 0x14142E200. About 250 variants tried.
- 16-byte closure copied onto its own slot (`movaps xmm0,[rsp+30h]; movdqa [rsp+30h],xmm0`): 0x140D4B350 and 13 others. In 0x140402A40 a position struct passed
  by value to 0x1403ACFE0 gives exactly this pair, which may help there.

## Rules I worked under

Submit only EQUAL with "build": "unit", nothing unclaimed. No guessed return, field or parameter types, no `__restrict`, no volatile reads or never-run volatile writes, no barrier in
a target or an own helper, no `p = p;`, no repeated stores, no dead code as steering. Unused arguments only from the reviewed table; 0 with a line that the value isn't known.
Off limits: Microsoft runtime, ICU, libcurl, libvpx, Botan, prebuilt protobuf runtime, FMOD.
Read `docs/CONSISTENCY.md`'s complaint before you submit and again if one comes back: names in the tree change after you match.
