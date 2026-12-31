# Lane 14 handoff (chat 2r-l14a), 2026-12-23 09:05 UTC

For a chat that has seen none of this work. 403 functions submitted, no claims held. Sources and scripts are in
`docs/handoff/lane14/` (here "the folder"). Everything open is listed below, best first. Treat it as leads: compare again before you rely on it.

## 1. Do this first: the compiler switch /GA

`/GA` ("optimize for a Windows application") tells the compiler that the code goes into an .exe. Thread-local variables, and with them the
guard of every function-local static, are then read as `mov rax, gs:[0x58]; mov rcx, [rax]`, which is what the image has everywhere. Our flags
don't have it, and `tools/pgo.py` rewrites the read afterwards. Where the guard stands in a loop, or the instructions around it moved, it can't.

Tested in a private copy with one line added to "flags" in build/config.json (nothing shared was changed):
- all 1,315 recorded functions with a guard: 1,303 give the same result as before, 12 change from EQUAL to DIFF (1404CCCF0 1404E3A60 1404E3F20 1404E4320 14051DDC0 140520030 140523150 140523380
  140600F10 14086E560 14086FB00 1407FEDC0). So a line per unit fits better than a flag for the whole project. Results and exact commands: `application-switch/README.md`.
- the 38 lookup tables of section 2: all 38 EQUAL with the tools now on main, so they don't need the combined pass 0b6fbe3ef1.
- 0x1400CBE80 and 0x140111680: EQUAL (`application-switch/`). Both use the written-out guard of ruling 1.
- apart from those, equal bytes with the sources on the board, which need cleaning first: 0x140C3F850 and 0x140EF8770 (declarations that disagree with recorded ones), 0x140CC94D0 (a volatile write
  in the target), 0x141203340 (a barrier in its own helper). Details in `application-switch/README.md`.
- 0x140F1ED20, 0x140F1EDD0, 0x140F1EE80, 0x140F35A10: two bytes left (section 3).

Status: reported to the coordinator at 08:57 UTC. **It needs the verifier's review and the coordinator's decision. Submit nothing that needs it before
you have the commit.** The coordinator's plan (08:59 UTC): lane 24 puts it on a branch, for the whole project only if every recorded unit stays equal (12 don't), otherwise as a line per unit; the new verifier reviews; the coordinator decides.
To repeat it: copy tools/ to a private root, link the rest, add `"/GA",` after `"/GS",` in that root's build/config.json, and run match.py there
(`scripts/root_s/m2`, `m2all FILE...`, `m2va LIST`).

## 2. Ready, waiting for a tool change: 38 lookup tables, 37 KB

`static-maps/VA.cpp`, one per function, with the agreed labels. Generators and notes: `static-maps/README.md`.
140151210 140151510 1401518D0 140186930 1401ACA00 140489C90 140493910 1405F5860 1405F9630 140600470
140600A10 1406239B0 140623DB0 140624210 1406246D0 140624B30 140624FF0 140625400 1406257F0 140625CC0
140625FE0 140626330 140626720 140626A40 140626D70 140627090 140627390 1406276E0 140627AB0 140627DD0
14064AAA0 14064ADF0 14064ECB0 140C43370 140C449D0 140C5CD20 140C773F0 140C82780
What they wait on, either one is enough:
- the combined pass 0b6fbe3ef1 on branch lane15-dropped-then-guard (match.py runs its dropped-argument pass and then its guard pass). Project notes say it was accepted at 08:58 UTC and
  lane 15 merges it, so main gets a new commit: ask the coordinator which one, or
- /GA from section 1.
When the coordinator names the commit: claim at most 7, run the logged match, check EQUAL and `"build": "unit"`, submit, next 7. All 38 unused arguments they
need are in the table already. 0x140600470's declaration of 0x141F70AE8 was settled today (BlzHashTable, as 0x1415286B0 records it).
The 39th of the family, 0x140060D80 (890 bytes), also looks a name up; not written yet.
The objects' destructors: each label names its address; match those that aren't recorded.

### The coordinator's rulings on form (they apply to more than these 38)
1. **Guard written out by hand**: allowed only where the plain `static` was tried and isn't equal, and the label has to say so. Keep exactly the compiler's sequence with
   the real addresses: epoch test, header, test for -1, construct, atexit, footer. Name the destructor's address in the label, because the compare doesn't check it, and match
   the destructor as a function of its own. If the original's real form turns up, it replaces this.
2. **Second name for the bucket pointer** (map + 8): allowed for reads only, with each read's address in the label.
3. **Constant references in the text compare**: allowed.

Later rulings, 08:50 UTC Dec 23:
- **Alignment added to a recorded type**: allowed when the object's address is a multiple of 16 and the original's code depends on it. Say both in a comment and keep the recorded
  declaration with its marker below it: `extern __declspec(align(16)) void* g;` then `extern void* g;   // 0x...`. (0x140089D50)
- **Second name for a base's vtable that the link folded with another**: allowed when the image loads the same address twice. Mark it as inferred, say that the link folded two identical
  tables, and let both names resolve to that address. (0x14066C7B0)
- **0x1404D6780 stays out**: equal only with the object's full type, which disagrees with its recorded declaration. A verified declaration wins, or the function stays out.
- If submit.py or the verifier refuses one of these, don't work around it, report what it said.

## 3. Close, with the exact difference

First use of something (`first-use/README.md`, sources there):
- The 19 open functions that have the allocator getter 0x140B3AC60 built in (guard 0x141FA3C10): 1400CBE80 and 140111680 solved (section 1). Next: 140C25470(235) 140114C80(308) 140AB1B60(427)
  140AB19B0(429) 1400E7B80(460) 1401F5920(480) 140C25670(524, never tried) 140114580(577) 1401F5380(621) 140C28270(630) 14130B730(814) 1402A0C70(845) 140076120(846) 140C284F0(1322) 1402E9170(2004)
  14029FEC0(3117). `scripts/v/al.py` holds the ready-made getter: replace the call or the `static` in the best source by its `GetAllocator()` and compare with /GA.
- 140AB1920 (129): the original has `call [rax+20h]; nop`, so it's a noexcept destructor compiled with `// iblis: eh:sc`. An earlier try (queue/attempted) has it equal except that nop, counted as loop padding,
  and $ip2state, not moved with the code. /GA should remove both; mine with eh:sc is still 7 bytes too long.
- 140F1ED20 140F1EDD0 140F1EE80 140F35A10 (174 each, PopcornFX setters): with /GA only `mov rdx,[rax+30h]; mov rdx,[rdx+rbx*8]` against rax for the first load. Tried: a local for the class, the list, the property,
  references, an array class with operator[].
- 14066B4D0 (232): one `movdqa [slot], xmm1` one instruction later than the original. 1402DB2A0 and six look-alikes (1402DB5F0 1402DABE0 1402DAF40 1402DB940 1402DBCA0 1412E43D0): the old count of the shared pointer
  is loaded three instructions too early. Move, swap, exchange and std::shared_ptr forms don't change it.
- 1401AE690: bytes equal, 6 unwind entries against 5. Run it with /GA.
- About 200 more open functions have a guard: `scripts/v/groups.py` lists look-alikes.

Growing arrays (`vector-growth/close/README.md`: 19 with sources, most are one swapped address operand or register pair). 73 of the family are in.
Not written yet: 140899700 140546DA0 140177040 1404CAC50 1404CE3D0 14050DC70 1406A07D0 and callers of 0x140177220 that don't use 0x14066C7B0.
Group 27 (14014ED20 and 11 look-alikes, 537 bytes each): right length, the second lookup passes (r9, rdx, r8) for (r8, rdx, r9). `group27/`.
Solved helper beside the caller: 140ABE140 140FE0DB0 140C3F350 140AD4030 140BD5E90 140A40480 140D06130 140188380 came closer; not tried by search: 14077DBB0 140A34B20 140669670 140C99E10 1407AEB50 1403FA800.
Fresh ones closest to a solved function: 1402DC800 1403FDD50 140550FA0 1411C77A0 140CB2750 14114B160 14121AF50 1411F6C80 14023CC80 141115AC0 1412CFB20 140F127F0 14103B970 140EF79B0 140C197E0.
Others with notes in queue/attempted: 1412B4290, 140F5BB50/140F50150/140F5E370, 1404810C0, 1405DBA40, 14120E660/1412103B0, 1408A1840, 1403EDB00, 140141860/140393830, 140F96150, 1411370B0, 1409C3C10, 1412C7330/1412A57C0,
14128F580/14128E230/14128E560 (rdi and r12 swapped, frame 0x10 larger), 140FA42C0/140FA4460.
Biggest property table: 140629980 (34,930 bytes); the generator fails on it.

## 4. Waiting for others
- 1405959A0: equal except loop padding after removed arguments: lane 15's 2552f8b42e (branch lane15-loop-padding), accepted at 08:58 UTC and being merged too.
- Seven functions with a jump out of reach (`/mnt/project-files/d2r/lane14/jump-reach/`): lane 13 or its successor submits them.
- 1407C9090: equal once argument 0 of 0x1407C46A0 is on the unused list. Both call sites leave rcx unset and the body overwrites it. The verifier checks every call site first.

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
