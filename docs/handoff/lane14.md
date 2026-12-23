# Lane 14 handoff (chat 2r-l14a), 2026-12-23 09:05 UTC

For a chat that has seen none of this work. 403 functions submitted, no claims held. Sources and scripts are in
`docs/handoff/lane14/` (here "the folder"). Everything open is listed below, best first. Treat it as leads: compare again before you rely on it.

## 1. Do this first: the compiler switch /GA

`/GA` ("optimize for a Windows application") tells the compiler that the code goes into an .exe. Thread-local variables, and with them the
guard of every function-local static, are then read as `mov rax, gs:[0x58]; mov rcx, [rax]`, which is what the image has everywhere. Our flags
don't have it, and `tools/pgo.py` rewrites the read afterwards. Where the guard stands in a loop, or the instructions around it moved, it can't.

Tested in a private copy with one line added to "flags" in build/config.json (nothing shared was changed):
- all 1,315 recorded functions with a guard: 1,303 give the same result as before, 12 change from EQUAL to DIFF (14053B590 140552310 1405527D0 140552BD0 14058C790 14058EA00 140591AE0 140591D10
  1406707C0 14086E560 14086FB00 140870000). So a line per unit fits better than a flag for the whole project. Results and exact commands: `application-switch/README.md`.
- the 38 lookup tables of section 2: all 38 EQUAL with the tools now on main, so they don't need the combined pass 0b6fbe3ef1.
- 0x1400E3490 and 0x140132DA0: EQUAL (`application-switch/`). Both use the written-out guard of ruling 1.
- apart from those, equal bytes with the sources on the board, which need cleaning first: 0x140CBAAA0 and 0x140F7CAA0 (declarations that disagree with recorded ones), 0x140D4D250 (a volatile write
  in the target), 0x141287E90 (a barrier in its own helper). Details in `application-switch/README.md`.
- 0x140FA3050, 0x140FA3100, 0x140FA31B0, 0x140FB9CE0: two bytes left (section 3).

Status: reported to the coordinator at 08:57 UTC. **It needs the verifier's review and the coordinator's decision. Submit nothing that needs it before
you have the commit.** The coordinator's plan (08:59 UTC): lane 24 puts it on a branch, for the whole project only if every recorded unit stays equal (12 don't), otherwise as a line per unit; the new verifier reviews; the coordinator decides.
To repeat it: copy tools/ to a private root, link the rest, add `"/GA",` after `"/GS",` in that root's build/config.json, and run match.py there
(`scripts/root_s/m2`, `m2all FILE...`, `m2va LIST`).

## 2. Ready, waiting for a tool change: 38 lookup tables, 37 KB

`static-maps/VA.cpp`, one per function, with the agreed labels. Generators and notes: `static-maps/README.md`.
140185AE0 140185DE0 1401861A0 1401C8D50 1401EF0D0 1404D63E0 1404E00F0 1406651A0 140668F70 14066FD20
1406702C0 140693540 140693940 140693DA0 140694260 1406946C0 140694B80 140694F90 140695380 140695850
140695B70 140695EC0 1406962B0 1406965D0 140696900 140696C20 140696F20 140697270 140697640 140697960
1406BA250 1406BA5A0 1406BE460 140CBE550 140CBFB30 140CDD430 140CFA210 140D04B10
What they wait on, either one is enough:
- the combined pass 0b6fbe3ef1 on branch lane15-dropped-then-guard (match.py runs its dropped-argument pass and then its guard pass). Project notes say it was accepted at 08:58 UTC and
  lane 15 merges it, so main gets a new commit: ask the coordinator which one, or
- /GA from section 1.
When the coordinator names the commit: claim at most 7, run the logged match, check EQUAL and `"build": "unit"`, submit, next 7. All 38 unused arguments they
need are in the table already. 0x14066FD20's declaration of 0x14205FEF8 was settled today (BlzHashTable, as 0x1415B6E30 records it).
The 39th of the family, 0x140065C80 (890 bytes), also looks a name up; not written yet.
The objects' destructors: each label names its address; match those that aren't recorded.

### The coordinator's rulings on form (they apply to more than these 38)
1. **Guard written out by hand**: allowed only where the plain `static` was tried and isn't equal, and the label has to say so. Keep exactly the compiler's sequence with
   the real addresses: epoch test, header, test for -1, construct, atexit, footer. Name the destructor's address in the label, because the compare doesn't check it, and match
   the destructor as a function of its own. If the original's real form turns up, it replaces this.
2. **Second name for the bucket pointer** (map + 8): allowed for reads only, with each read's address in the label.
3. **Constant references in the text compare**: allowed.

Later rulings, 08:50 UTC Dec 23:
- **Alignment added to a recorded type**: allowed when the object's address is a multiple of 16 and the original's code depends on it. Say both in a comment and keep the recorded
  declaration with its marker below it: `extern __declspec(align(16)) void* g;` then `extern void* g;   // 0x...`. (0x14009A450)
- **Second name for a base's vtable that the link folded with another**: allowed when the image loads the same address twice. Mark it as inferred, say that the link folded two identical
  tables, and let both names resolve to that address. (0x1406DC3E0)
- **0x140544FD0 stays out**: equal only with the object's full type, which disagrees with its recorded declaration. A verified declaration wins, or the function stays out.
- If submit.py or the verifier refuses one of these, don't work around it, report what it said.

## 3. Close, with the exact difference

First use of something (`first-use/README.md`, sources there):
- The 19 open functions that have the allocator getter 0x140BB4BD0 built in (guard 0x142093228): 1400E3490 and 140132DA0 solved (section 1). Next: 140CA0F80(235) 140136FB0(308) 140B2BC00(427)
  140B2BA50(429) 140103FA0(460) 14023A5D0(480) 140CA1180(524, never tried) 1401368B0(577) 14023A030(621) 140CA3D80(630) 14139A590(814) 1402E8A80(845) 1400825D0(846) 140CA4000(1322) 1403323B0(2004)
  1402E7CD0(3117). `scripts/v/al.py` holds the ready-made getter: replace the call or the `static` in the best source by its `GetAllocator()` and compare with /GA.
- 140B2B9C0 (129): the original has `call [rax+20h]; nop`, so it's a noexcept destructor compiled with `// iblis: eh:sc`. An earlier try (queue/attempted) has it equal except that nop, counted as loop padding,
  and $ip2state, not moved with the code. /GA should remove both; mine with eh:sc is still 7 bytes too long.
- 140FA3050 140FA3100 140FA31B0 140FB9CE0 (174 each, PopcornFX setters): with /GA only `mov rdx,[rax+30h]; mov rdx,[rdx+rbx*8]` against rax for the first load. Tried: a local for the class, the list, the property,
  references, an array class with operator[].
- 1406DB100 (232): one `movdqa [slot], xmm1` one instruction later than the original. 140324790 and six look-alikes (140324AE0 1403240D0 140324430 140324E30 140325190 1413730A0): the old count of the shared pointer
  is loaded three instructions too early. Move, swap, exchange and std::shared_ptr forms don't change it.
- 1401F0DC0: bytes equal, 6 unwind entries against 5. Run it with /GA.
- About 200 more open functions have a guard: `scripts/v/groups.py` lists look-alikes.

Growing arrays (`vector-growth/close/README.md`: 19 with sources, most are one swapped address operand or register pair). 73 of the family are in.
Not written yet: 14090AD20 1405B5870 1401B4990 1405394F0 14053CC70 14057C680 1407104D0 and callers of 0x1401B4B70 that don't use 0x1406DC3E0.
Group 27 (140183680 and 11 look-alikes, 537 bytes each): right length, the second lookup passes (r9, rdx, r8) for (r8, rdx, r9). `group27/`.
Solved helper beside the caller: 140B38100 141065080 140CBA590 140B4DF90 140C512D0 140ABA270 140D06130 1401CA790 came closer; not tried by search: 1407EECD0 140A34B20 1406D92A0 140D1CA20 14081FC70 140445E10.
Fresh ones closest to a solved function: 140325CF0 140449360 1405BFA10 14124C140 140D356E0 1411CF930 14129FAA0 14127B780 140283C20 14119A180 141350FC0 140F96B20 1410BFC40 140F7BCE0 140C95110.
Others with notes in queue/attempted: 14133AD40, 140FDFE20/140FD4420/140FE2640, 1404CD4F0, 14064B1F0, 1412931B0/141294F00, 140912E60, 1404395B0, 14016FDA0/1403EBE00, 14101A420, 1411BB770, 140A36900, 1413529D0/14132BD70,
141315AF0/1413147B0/141314AE0 (rdi and r12 swapped, frame 0x10 larger), 141028590/141028730.
Biggest property table: 140699510 (34,930 bytes); the generator fails on it.

## 4. Waiting for others
- 140604870: equal except loop padding after removed arguments: lane 15's 2552f8b42e (branch lane15-loop-padding), accepted at 08:58 UTC and being merged too.
- Seven functions with a jump out of reach (`/mnt/project-files/d2r/lane14/jump-reach/`): lane 13 or its successor submits them.
- 14083A250: equal once argument 0 of 0x140835860 is on the unused list. Both call sites leave rcx unset and the body overwrites it. The verifier checks every call site first.

## 5. Not ours
Library code, leave alone: bgs-sdk (0x141129000 up), Botan (42 functions in `/mnt/project-files/d2r/lane14/botan-like.txt`), curl, ICU, FMOD, libvpx, the protobuf runtime. submit.py refuses `middleware` marks:
check build/functions.json before you start on a group. Nine finished bgs-sdk helpers lie in `/mnt/project-files/d2r/lane14/bgs-sdk/`.

## 6. What worked, what didn't
- `levers.md` has every source form that solved something here. The three with the most hits: a constant reference to a local, a one-member struct around a pointer, and the solved body of a callee in the unit as
  `static __declspec(noinline)` with its address.
- Porting from a solved look-alike beats writing from scratch: `scripts/home_s/simrank.py` ranks, `nport.py DST SRC` ports. `clusters.txt` lists 314 groups of look-alikes (state of Dec 22).
- Automatic search over near misses is mostly used up: one edit, two edits, whole-file edits and helper bodies ran over all of them (`search/`). Three edits deep stopped at 735 of 990; it solved little per hour.
- Read every search hit before submitting. Refused: volatile or `__restrict` tricks, barriers in the target or in a helper of our own, new uninitialised variables, changed parameter or return types.
- Keep recorded declarations as they are. A line `// iblis: differs` isn't a way round a verified one.

## 7. Scripts
`scripts/` has them with the paths they expect: `bin/` on PATH, `root_s/` in /root/s, `root_s_perm/` in /root/s/perm, `home_s/` in /home/claude/s, `v/` in /home/claude/v, repo in /home/claude/iblis-2r. Change the chat id in go.sh and submit.sh.
- `go.sh VA...` pulls, claims (7 at most), runs the logged match, submits. Check `ls -d queue/submitted/VA` after it.
- `mm VA` scratch compare; `dd2 VA` and `ddr.py VA` show the difference by instruction; `dis VA SIZE` disassembles.
- `qz VA gen.py` scores a list of variants (TEXTS and LAB in gen.py), `v/pick.sh` compares each with the real tool, `b5 VA src.cpp d=3` searches edits.
- Not in the repo because of size: the search results and best sources, `/mnt/project-files/d2r/lane14/search/` (s3.jsonl, s4.jsonl, best-sources.tgz).
