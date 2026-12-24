# Handoff from lane 18 (chat 2r-l18v), 2026-12-23

297 new functions submitted, all equal as unit builds. Nothing is claimed. Near sources are in `lane18/sources/`, scripts in `lane18/scripts/`,
the small programs that wrote whole families in `lane18/generators/`. None of the sources uses `volatile`, a compiler barrier or `__restrict`.

## What to do next, best first
1. **PopcornFX point searches, 0x141020000 to 0x141034000.** Fifteen open functions walk the same grid of cells. Solved: 0x140FAD600, 0x140FAC150,
   0x140FAC560, 0x140FAD1F0 (sinks for 4 and 3 floats), 0x140FABD40 (2 floats), 0x140FA6C30 and 0x140FA64C0 (nearest point). `generators/grid.py`
   (`base()`) turns 0x140FAD600 into a sibling: object layout, element type, flush and finish calls.
   - 0x140FACDF0: near, only esi and ebp swapped (point counter against element index), so the row offset is worked out in the other register. The
     8-byte vector is copied through rax: a class whose copy constructor and assignment copy a union's `long long`. Source included.
   - What made 0x140FABD40 equal: `const View<T> tView = ...GetStream(...)` as a named local, `operator[]` that returns `const T&`, a position copied
     inside `Add`, `_mm_and_ps(mask, pPoint[i])` with an index instead of a moving pointer.
   - Not started, same walk with another inner loop: 0x140FA86F0, 0x140FA8B00, 0x140FA79A0 (Normalize, 0x140FAE530), 0x140FA9800 (calls 0x140FAF620 and
     0x140F42A30), 0x140FAC960. Then 0x140F98CF0, 0x140F999B0, 0x140FA8F30, 0x140FA7E10, 0x140F99010, 0x140FAA650, 0x140FA6800, 0x140FA8290.
     `CellRange` needs a name of its own in each unit, its layout differs from the one recorded with 0x140FA6C30.
2. **Battle.net services, 0x1410E8000 to 0x1412D0000.** About 200 open functions (150 KB) with many solved models. `area.py LO HI` lists the open ones.
   - service registration: 0x14123C860. Registration and callbacks: 0x1410740C0, 0x14109ABB0.
   - message callbacks: 0x1410B7B10, 0x14106CB90, 0x141067620, 0x14109C050. Clearing with locks: 0x14106D110, 0x1410679C0.
   - oneof accessor: 0x141208610. A call with a reply message on the stack: 0x141196DB0, 0x1411FFEA0, 0x1411FFFF0.
   - Read and worth a try: 0x141074BF0, 0x1410A1780, 0x1410C2C40, 0x14120D570 (close to 0x14118A2E0), 0x1410729D0 (close to 0x1410C17C0).
3. **`lane18/near.txt`**: open functions with the solved one they look most like (likeness, open, solved, instructions, A = tried before, open look-alikes).
   Untried and high: 0x14014ED20 and 0x14014EFD0 (0x1400EDFF0), 0x1408C3A10, 0x140FFF4A0, 0x140FA4460 and 0x140FA42C0 (0x140FA47A0), 0x1402AE5D0,
   0x1400EDDC0 and 0x1400DCEF0, 0x140847660, 0x1404EB590, 0x1405AC970, 0x140173420, 0x14030DDD0, 0x1412CFB20, 0x140BFE710. Rebuild it with
   `clus.py build P 4` (P = 0 to 3), then `alike.py`. `tw.sh SOLVED OPEN` shows what differs, `k.sh VA` the code with its callees.
4. **Readers of the busy flag at +0x50819C**: 0x1400D0950, 0x14061DDE0, 0x14063DDE0, 0x140B92930, 0x140B92D40, 0x140B93EB0, 0x140BBC080, 0x140BBD760.
   `std::atomic<int>::load()` is allowed for this field only, with a comment that names the locked write at 0x140C38AA5.
5. **More look-alike groups**: 0x140F635A0/8780/8F00/9680/9E00 (925 bytes, every callee known) and 0x140F63950/8B30/92B0/9A30/A1B0;
   0x140F53EF0/84D0/87E0/8E90/9450; 0x140E695A0/DFD0/E6E0; 0x1405F25A0/0x140B9E820/0x140B9EB30. For array pushes see "the push that works n + 1 out twice"
   in docs/MATCHING_LESSONS.md.

## Near misses and what blocks them
| function | what is left |
|---|---|
| 0x141080920 (5 KB) | one stack slot: the last callable's capture sits above the info record instead of below |
| 0x14109AF10 | r14 and r15 swapped (this and the bucket index) |
| 0x1408531A0, 0x140852DD0, 0x14068EDA0 | one byte, `lea rcx,[rdi+rbx]` against `[rbx+rdi]` in the last move loop |
| 0x14050C0B0, 0x1414575B0 | array swap, one or three instructions |
| 0x140BBE410, 0x140BBE220 | allocator loaded before the vtable store; order of the has-bits and the final `mov rax,rsi` |
| 0x1402E0780 | rbx and rdi swapped |
| 0x1409C3C10, 0x1407977C0 | registers; solving 0x1407977C0 frees five callers, 0x1409C3C10 frees 0x1409D8A30 and 0x1409D9DC0 |
| 0x14106D480, 0x141097270, 0x140B4DC60, 0x141478AE0, 0x140F8F380, 0x14028CDA0, 0x1402AE3E0, 0x14069C6C0 | equal only with a barrier or a volatile read, which the rules refuse |
| 0x1400E0F10 | relies on edx being kept across 0x14006C1A0, solve that first |
| 0x1402EBBC0, 0x1402EBE20, 0x14044D6B0 | hold a deliberate null read |
| maths block 0x140E2CB50 to 0x140E51CC0 | forms in `lane18/popcornfx-forms.md`, the file name of each source says what is left |

## Held or open rulings
- 0x1410FB1D0: needs a matcher change that puts a constant 0 at the call. 0x140AEA220: volatile context pointer.
- 0x140E4DA40 and 0x140E4DC00: equal with an identity swizzle, allowed only when one shared helper explains several functions. Sources included.
- 0x140ACC180 and 0x140ACEA70: equal, sources included; check first whether they are recorded by now.

## Source forms that worked
- **Callable with a bound call stored inline**: a holder base class with the bound call, the real virtual class derived from it, made with placement new;
  one class for each message, or the compiler shares the table's address (0x1410740C0).
- **Allocation shown as `mov r9,[rdx+8]; call r9`** in a loop-free setup: a small inline `AllocFrom(IAllocator*, n, a)` with a plain virtual call (0x1410B7B10).
- **An info record in the wrong stack slot**: give it a constructor with an empty body (0x14106CB90).
- **Two places joined in one copy call**: one variable for "where", set in both arms of the test, and the copy after it (0x14109C050).
- **Locks with a kept pointer**: explicit EnterCriticalSection and LeaveCriticalSection, the pointer in a local (0x1410679C0). A guard class swaps registers.
- **A field read again after a conditional store**: hand the whole string by const reference to a small inline function (0x141065080).
- **Zeroed twice, or a zero kept in a register**: a wrapper struct with one member that has a constructor, `new (&x) Wrapper()` (0x140ACC180).
- **Map lookup that gives {node, bucket, end}**: `struct Found { Node* v; } t; t.v = *ppSlot; return It(t.v, ...)` (0x1400EDBA0 and seven more).
- **`[rsi+rbx-8]` against `[rbx+rsi-8]` in a move loop**: name the element first, `T& tFrom = *p;`, and write that loop out in the function (0x1404CEF70).
- **One bool shared by two ends with destructors**: an inline function that holds the locals and returns early (0x140379D00).

## Tried without success
- Comparing 533 saved near sources again with today's tools (`rej.py`): every one that is equal now broke a rule or is library code. 0x141065080 and
  0x14122EFC0 were then solved cleanly. Worth another run after the next matcher change, not before.
- Automatic mutation (`am.sh`) finds steps, but nearly every hit leans on a barrier. Read each one before using it.
- Sweeps over unused parameters, callee knowledge and frame layout (`arity.py`, `addarg.py`, `frames.py`, `keepreg.py`, `knowsweep.py`) are exhausted.

## Running the scripts
They expect the repo at /home/claude/iblis-2r, scripts in /home/claude/scripts, generators in /home/claude/gen, work files in /home/claude/exp, and
`perm.py` in /root/s/perm. `bulk.py VA FILES` ranks sources by instruction difference (one run per function at a time, it shares a folder); it ignores
jump targets and names, so confirm with tools/match.py. `batch.py VA=FILE ...` pulls, claims, matches and submits; read its output, it says nothing when
someone else holds the claim.
