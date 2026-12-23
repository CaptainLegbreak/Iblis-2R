# Handoff from lane 18 (chat 2r-l18v), 2026-12-23

297 new functions submitted, all equal as unit builds. Nothing is claimed. Near sources are in `lane18/sources/`, scripts in `lane18/scripts/`,
the small programs that wrote whole families in `lane18/generators/`. None of the sources uses `volatile`, a compiler barrier or `__restrict`.

## What to do next, best first
1. **PopcornFX point searches, 0x141020000 to 0x141034000.** Fifteen open functions walk the same grid of cells. Solved: 0x1410318D0, 0x141030420,
   0x141030830, 0x1410314C0 (sinks for 4 and 3 floats), 0x141030010 (2 floats), 0x14102AF00 and 0x14102A790 (nearest point). `generators/grid.py`
   (`base()`) turns 0x1410318D0 into a sibling: object layout, element type, flush and finish calls.
   - 0x1410310C0: near, only esi and ebp swapped (point counter against element index), so the row offset is worked out in the other register. The
     8-byte vector is copied through rax: a class whose copy constructor and assignment copy a union's `long long`. Source included.
   - What made 0x141030010 equal: `const View<T> tView = ...GetStream(...)` as a named local, `operator[]` that returns `const T&`, a position copied
     inside `Add`, `_mm_and_ps(mask, pPoint[i])` with an index instead of a moving pointer.
   - Not started, same walk with another inner loop: 0x14102C9C0, 0x14102CDD0, 0x14102BC70 (Normalize, 0x141032800), 0x14102DAD0 (calls 0x1410338F0 and
     0x140FC6D00), 0x141030C30. Then 0x14101CFC0, 0x14101DC80, 0x14102D200, 0x14102C0E0, 0x14101D2E0, 0x14102E920, 0x14102AAD0, 0x14102C560.
     `CellRange` needs a name of its own in each unit, its layout differs from the one recorded with 0x14102AF00.
2. **Battle.net services, 0x1410E8000 to 0x1412D0000.** About 200 open functions (150 KB) with many solved models. `area.py LO HI` lists the open ones.
   - service registration: 0x1412C13B0. Registration and callbacks: 0x1410F8460, 0x14111F2E0.
   - message callbacks: 0x14113C150, 0x1410F0E70, 0x1410EB8F0, 0x141120780. Clearing with locks: 0x1410F13F0, 0x1410EBC90.
   - oneof accessor: 0x14128D160. A call with a reply message on the stack: 0x14121B5F0, 0x1412849F0, 0x141284B40.
   - Read and worth a try: 0x1410F8F90, 0x141125EB0, 0x141147280, 0x1412920C0 (close to 0x14120EB20), 0x1410F6D70 (close to 0x141145E00).
3. **`lane18/near.txt`**: open functions with the solved one they look most like (likeness, open, solved, instructions, A = tried before, open look-alikes).
   Untried and high: 0x140183680 and 0x140183930 (0x14010D3B0), 0x140935280, 0x141083770, 0x141028730 and 0x141028590 (0x141028A70), 0x1402F63E0,
   0x14010D180 and 0x1400F8DE0, 0x1408B8B60, 0x140559E30, 0x14061C150, 0x1401B0D70, 0x140359070, 0x141350FC0, 0x140C79D10. Rebuild it with
   `clus.py build P 4` (P = 0 to 3), then `alike.py`. `tw.sh SOLVED OPEN` shows what differs, `k.sh VA` the code with its callees.
4. **Readers of the busy flag at +0x50819C**: 0x1400E80A0, 0x14068D810, 0x1406AD5A0, 0x140C0D600, 0x140C0DA10, 0x140C0EB70, 0x140C37090, 0x140C38790.
   `std::atomic<int>::load()` is allowed for this field only, with a comment that names the locked write at 0x140C38AA5.
5. **More look-alike groups**: 0x140FE7870/8780/8F00/9680/9E00 (925 bytes, every callee known) and 0x140FE7C20/8B30/92B0/9A30/A1B0;
   0x140FD81C0/84D0/87E0/8E90/9450; 0x140EED8D0/DFD0/E6E0; 0x140661EE0/0x140C194F0/0x140C19800. For array pushes see "the push that works n + 1 out twice"
   in docs/MATCHING_LESSONS.md.

## Near misses and what blocks them
| function | what is left |
|---|---|
| 0x141104CE0 (5 KB) | one stack slot: the last callable's capture sits above the info record instead of below |
| 0x14111F640 | r14 and r15 swapped (this and the bucket index) |
| 0x1408C46A0, 0x1408C42D0, 0x1406FE9D0 | one byte, `lea rcx,[rdi+rbx]` against `[rbx+rdi]` in the last move loop |
| 0x14057AAC0, 0x1414E5BE0 | array swap, one or three instructions |
| 0x140C39440, 0x140C39250 | allocator loaded before the vtable store; order of the has-bits and the final `mov rax,rsi` |
| 0x140329C40 | rbx and rdi swapped |
| 0x140A36900, 0x1408088E0 | registers; solving 0x1408088E0 frees five callers, 0x140A36900 frees 0x140A4B720 and 0x140A4CAB0 |
| 0x1410F1760, 0x14111B920, 0x140BC8000, 0x141507120, 0x141013650, 0x1402C1170, 0x1402F61F0, 0x14070C390 | equal only with a barrier or a volatile read, which the rules refuse |
| 0x1400FD190 | relies on edx being kept across 0x140075CF0, solve that first |
| 0x1403359A0, 0x140335F80, 0x140498F90 | hold a deliberate null read |
| maths block 0x140EB0E20 to 0x140ED5F90 | forms in `lane18/popcornfx-forms.md`, the file name of each source says what is left |

## Held or open rulings
- 0x14117F6F0: needs a matcher change that puts a constant 0 at the call. 0x140B64180: volatile context pointer.
- 0x140ED1D10 and 0x140ED1ED0: equal with an identity swizzle, allowed only when one shared helper explains several functions. Sources included.
- 0x140B46140 and 0x140B489D0: equal, sources included; check first whether they are recorded by now.

## Source forms that worked
- **Callable with a bound call stored inline**: a holder base class with the bound call, the real virtual class derived from it, made with placement new;
  one class for each message, or the compiler shares the table's address (0x1410F8460).
- **Allocation shown as `mov r9,[rdx+8]; call r9`** in a loop-free setup: a small inline `AllocFrom(IAllocator*, n, a)` with a plain virtual call (0x14113C150).
- **An info record in the wrong stack slot**: give it a constructor with an empty body (0x1410F0E70).
- **Two places joined in one copy call**: one variable for "where", set in both arms of the test, and the copy after it (0x141120780).
- **Locks with a kept pointer**: explicit EnterCriticalSection and LeaveCriticalSection, the pointer in a local (0x1410EBC90). A guard class swaps registers.
- **A field read again after a conditional store**: hand the whole string by const reference to a small inline function (0x1410E9350).
- **Zeroed twice, or a zero kept in a register**: a wrapper struct with one member that has a constructor, `new (&x) Wrapper()` (0x140B46140).
- **Map lookup that gives {node, bucket, end}**: `struct Found { Node* v; } t; t.v = *ppSlot; return It(t.v, ...)` (0x14010CF60 and seven more).
- **`[rsi+rbx-8]` against `[rbx+rsi-8]` in a move loop**: name the element first, `T& tFrom = *p;`, and write that loop out in the function (0x14053D810).
- **One bool shared by two ends with destructors**: an inline function that holds the locals and returns early (0x1403C59D0).

## Tried without success
- Comparing 533 saved near sources again with today's tools (`rej.py`): every one that is equal now broke a rule or is library code. 0x1410E9350 and
  0x1412B3B10 were then solved cleanly. Worth another run after the next matcher change, not before.
- Automatic mutation (`am.sh`) finds steps, but nearly every hit leans on a barrier. Read each one before using it.
- Sweeps over unused parameters, callee knowledge and frame layout (`arity.py`, `addarg.py`, `frames.py`, `keepreg.py`, `knowsweep.py`) are exhausted.

## Running the scripts
They expect the repo at /home/claude/iblis-2r, scripts in /home/claude/scripts, generators in /home/claude/gen, work files in /home/claude/exp, and
`perm.py` in /root/s/perm. `bulk.py VA FILES` ranks sources by instruction difference (one run per function at a time, it shares a folder); it ignores
jump targets and names, so confirm with tools/match.py. `batch.py VA=FILE ...` pulls, claims, matches and submits; read its output, it says nothing when
someone else holds the claim.
