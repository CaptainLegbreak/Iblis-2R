# Lane 27 (chat 2r-l27b), Dec 23 2026

## 1. State (20:35 UTC)
107 functions submitted: the PopcornFX point searches (0x14101CFC0 to 0x1410318D0) and their averaging helpers (0x141032520 to 0x141033770), the
Battle.net and lobby message readers (protobuf lite parsers), and since 19:15 UTC functions close to a solved one all over the image, written in
batches of 7 to 13 first versions. Nothing claimed.

How the batches work: `open.py` lists every open function with the most similar matched one (about 10,300 are untried). Read the disassembly beside
the twin's source, write a first version of each from the twin (`gen/b24.py` to `b44.py` show it: `tw(twin, new, (old text, new text), ...)`), compile
and compare them all with `all.sh`, then change the close ones together. About four in ten are equal at the first or second try when the likeness is
0.6 or more.

## 2. Given back, and the exact difference
| function | difference |
|---|---|
| 0x14102F690, 0x14102F1B0 | one `imul`: the image overwrites the element index, ours the stride. In the recorded 0x14102CDD0 an unrolled `+=` against a loop switches this; it doesn't here |
| 0x14102E460 | the image spills the grid pointer, ours keeps it in r13 |
| 0x14101D780 | operand order in the square root step, rbp and r14 swapped for the sink |
| 0x14101D2E0, 0x1410310C0 | a few registers, one operand order. Worth another try with the forms in section 3 |
| 0x141032150 (four ints), 0x141032210 (three ints) | average of a sum: four: weight in xmm2 and inverse in xmm1, ours one lower; three: the image converts y, z, then x and stores all three at the end |
| 0x1413C0370 | equal with `lane27/checker/ltcg-table-pad.patch` (padding before a jump table) |
| 0x14121DCD0, 0x1412208F0 | the caller drops argument tag_size of 0x141222BC0; a constant stand-in would free the first |
| 0x1412931B0, 0x141294F00 | two dropped arguments of 0x141294720 |
| 0x1411C70E0, 0x1411D1630, 0x1412A1230, 0x140EB0800, 0x140EB0870, 0x140EB0B10, 0x140EB0B80, 0x140ED2170, 0x140805800 | see the release notes in history |

Close, sources in the shared folder under `d2r/lane27/work` (best file, instructions off):

| function | file | difference |
|---|---|---|
| 0x14005CFA0 | xh6.cpp | 1: `and [rdi+10h],rbp` one place early. Inlined by many |
| 0x140202BC0, 0x140202DE0 | f.cpp | register of one sum (eax, ours ecx), operand order in two `lea` |
| 0x14138B360 | x201.cpp | the null result of the block's `new` isn't folded; one load early |
| 0x1413529D0, 0x14132BD70 | g1.cpp | code equal as a compiler-made deleting destructor (`thunk vdtor:`) of a class derived from std::exception, but the base's own destructor 0x140B18DF0 was built without /EH and then differs |
| 0x141191DE0 | b.cpp | 1: the first read's temporary isn't stored |
| 0x140FDFE20 | a.cpp | order of two stores |
| 0x14008B000 | b.cpp | allocator call goes through r9 instead of rax |
| 0x1407BB040 | f.cpp | order of the captured values against the first pool call |
| 0x140BCE330 | d.cpp | `setne` instead of a branch over `xor` |
| 0x140421180 | a.cpp | one compare before a store instead of after |
| 0x1404D5600, 0x14134B330, 0x140C2EA70, 0x140980C50, 0x1402DF7C0, 0x140D81910, 0x141040120, 0x140805C30, 0x1410BFC40, 0x14097DA40, 0x14097D8E0, 0x140239BF0, 0x140912E60, 0x140A36900, 0x14080C030, 0x1410C2440 | | registers |
| 0x1407088B0, 0x140C21E60, 0x140B473C0, 0x1403CFC90, 0x1414E5BE0, 0x1408146F0, 0x140D80780, 0x140D20300, 0x140C57D30, 0x14080F530 | | registers or order, 5 to 30 instructions |

Unused argument candidates: 0x1409C3E50 args 3 and 4 (caller 0x140947BE0), 0x140443020 arg 4 (0x140443360), 0x140C0BEC0 args 3 and 4 (0x141346670),
0x140205770 arg 4 (0x14020BDD0, otherwise equal), 0x1405BC140 arg 0 (0x1405BAE20), 0x14053ACD0 arg 1 (0x140535BE0), 0x14053BE20 arg 0 (0x1405366A0),
0x14080F290 arg 2 (0x14080F0A0), 0x140817A50 arg 2 (0x14080E900), 0x1408DC8A0 arg 0 (0x1408DCC00), 0x1408D2F90 and 0x1408D3830 arg 1 (0x1408D2A80,
0x1408D2C50), 0x1413B2170 args 1 and 6 (0x14138F870).

A form without volatile for the repeated string readers: `ElementAt(i)` that returns the element pointer from an inline function reading `size` and
`elements` afresh. Equal on the recorded 0x141293970, which has a volatile read; 0x1412167E0, 0x1411B35F0 and 0x140745690 look like the same case.

## 3. PopcornFX containers of points: what made them equal
- `// iblis: fp:fast` for nearly all (a bare `ucomiss` and `je`, no `jp`). 0x14101DC80 and 0x14101D780 are fp:precise.
- Small callees (0x14102A520, 0x14102A540, 0x141022680, 0x141033920, 0x141033940, 0x140943F50, 0x140943F90, 0x140F5CB70, 0x140F5CBC0, 0x141032140) go
  into the unit with their recorded body as `static __declspec(noinline)` and their marker. The compiler then knows their registers: xmm1 instead of
  xmm0 after the call, r8 kept.
- The cell key, the low corner and the high corner are three locals, the corners structs of four named ints, not `int a[4]`.
- The shared invalid index is a one-member struct. Two early ways out, each with its own inlined Finish().
- `nStep = 0` stands after `nHash &= nMask`. No local for the scale: `pGrid->fInverseCellSize * fRadius` at each use.
- Bounds of values: `Find(pSelf, void* pContext, const unsigned int& nFirst, unsigned int nSecond)`, only the first index by reference.
- Value sums: a vector with `operator[]`, `tSum += *pValue * fWeight`, the operators looping over the components. One, two, three and four components,
  float and int, all come from the same text. Int times float: all products into a float array first, then a second loop casts.
- A pair of floats averaged and stored as one 8-byte move: `operator*` copies (`Vec t = *this;` with a copy constructor written out), then `t.a[i] *= f` in a
  loop; `operator/` is `*this * (1.0f / f)`.
- Smallest and largest of two vectors: a constructor `Vec(const Vec& a, const Vec& b, Smaller)` that writes each component. Helpers that return a vector by value
  put the temporaries elsewhere in the frame. For ints `Min: a >= b ? b : a` and `Max: b <= a ? a : b`; with four components both take and return
  `const int&`.
- The Flush helpers: `if (nNew > 0)` around the loop, the walking pointers declared inside it (weights, then values), both stepped at the end of the body. The span's
  constructor writes the flags first.
- `_mm_cmp_ps(a, b, _CMP_NEQ_UQ)` keeps the operands in order; `_mm_cmpneq_ps` may swap them. A constant that the image loads before the loop is a named global.
- Small harmless edits (a named bool for a test, `!=` for `<`, a flipped early return) switch `rcx + r9` against `r9 + rcx`. scripts/tsearch.py stacks such edits
  until nothing differs, shrink.py keeps the ones needed.

## 4. Forms that made the later ones equal
- `// iblis: std:c++17` changes the order of evaluation: the right side of `=` first, and a virtual call `p->Allocate(n, 16)` becomes `mov rcx,rax`, the
  arguments, `mov rax,[rax]`, `call [rax+8]`. The other form, `mov rcx,[rax]; mov r9,[rcx+8]; mov rcx,rax; call r9`, is an explicit read of the slot into
  a local function pointer.
- A map's `*Get(key) = Entry(kind, a, b)` under c++17 with a real constructor and move assignment gives the image's store order and home slots (0x14139FF70);
  the entry's default constructor has to be `= default` so that the new node is zeroed first.
- A move constructor that swaps with an empty object, against one that copies and clears, decides whether a zero is kept in a register (0x14138B360).
- Free through an inline helper that takes the pointer (`FreeText(p)`) loads the pointer before the allocator call.
- A string view's members copied one by one (constructor `p(..), n(..)`) fix registers in copy constructors.
- An element moved member by member needs its constructor written out; the compiler's own copies it in 16 and 8 byte pieces.
- `sar`, `cmovs` in max: `return a < b ? b : a;` by const reference with `Max(nRequired, 8)`.
- A load through a local (`Object* const p = tEntry.pObject;`) removes a second read after a locked decrement (0x140821730).
- Game skill functions: the missing `lea rdx` before 0x1407C0350 is its dropped argument; the checker handles it, so 1 line in the comparison is equal.
- `__std_terminate` in the unwind data: a noexcept function inlined around a call that may throw; the callee is declared `noexcept(false)`.

Generators: `fl3.py` with `flush2.cpp` (averaging helpers), `ps1.py` (point searches), `t2.py` (first group), `pbm2.py` (message parsers), `b24.py` and
`b41.py` (first versions from twins), `open.py` (the list), in `docs/handoff/lane27`.
