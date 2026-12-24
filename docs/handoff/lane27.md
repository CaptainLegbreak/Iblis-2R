# Lane 27 (chat 2r-l27b), Dec 23 and 24 2026

## 1. State (02:15 UTC, Dec 24)
172 functions submitted: the PopcornFX point searches (0x14101CFC0 to 0x1410318D0) and their averaging helpers (0x141032520 to 0x141033770), the
Battle.net and lobby message readers (protobuf lite parsers), and since 19:15 UTC functions close to a solved one all over the image, written in
batches of 7 to 13 first versions (about 280 written). Nothing claimed.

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

Close ones added on Dec 24 (same folder; "a/b" is changed instructions with registers ignored / counted):

| function | file | difference |
|---|---|---|
| 0x140D1B660, 0x1411483D0, 0x141148280, 0x1414E9390 (tree map insert that returns node and flag) | c.cpp, 0x1414E9390 b.cpp | 0/26: result pointer (r14 in the image) and child slot (rsi) swapped. 0x140820FB0 is the same function with another key (0x140A90DF0, 0x140AAF880 and 0x141164B20 too, but they are library code), not written |
| 0x140A602D0 | d.cpp | the same tree with a pair key: the found node stays in rax, ours in r11 |
| 0x140C69950 | d.cpp | 1: a string's data pointer stored before the zeros above it |
| 0x140EE8F80 | f.cpp | 0/72: the image reads the other object's flags first |
| 0x1406DB100 | q1.cpp | 1: `lea rcx` one store early, after the zeroing |
| 0x1403D63B0 | c.cpp | 3/35: r14 and r15 |
| 0x140D3DBF0 | c.cpp | 0/12: the table pointer in rax, the offset in rcx, ours the other way |
| 0x14134DFC0 | b.cpp, a.cpp | the image reads the state pointer again into rcx after `lock xadd` |
| 0x140B1B960 | c.cpp | 3: the tagged pointer in rdx, ours rcx |
| 0x140B1DBD0 | b.cpp | 6: the zero is made at the entry and used for `edx = 1` |
| 0x140932D80 | b.cpp | second loop keeps r8d and rdx, ours edx and rax |
| 0x14057B0B0 | n.cpp | the move loop runs with a pointer to +8 of the source |
| 0x140C3A330 | a.cpp | 64.0f in xmm6, 2^63 in xmm7, ours the other way |
| 0x14150D140 | b.cpp | three-way compare of 16-bit text: `test eax` after `xor eax` stays in the image |
| 0x1401E38C0, 0x1404826B0, 0x1401D0C70, 0x140BCE820, 0x140237070, 0x14063B410, 0x140F05150, 0x141340270, 0x1407E2D60, 0x140D06830, 0x1407E8880, 0x1402DDC70, 0x1407D17B0, 0x140933570, 0x1405F85E0, 0x1407E4BB0, 0x1401669C0, 0x140920A20, 0x1402F6FE0, 0x14062AC00, 0x1410447C0, 0x1407EC4D0, 0x140C81D20 | latest letter | registers or order |
| 0x140549230, 0x1408C4C40, 0x1405C7360, 0x1408F5DF0, 0x1408C4E40, 0x1405C6E40 (string any manager, 504 bytes each) | E.cpp or a.cpp | 3 bytes: value pointer of case 3 in rcx, ours rax |
| 0x1413118B0, 0x14130F410, 0x14130F130, 0x141313170, 0x14130F6F0, 0x14130FCB0, 0x141318F70, 0x141311580, 0x1413170A0, 0x1413AE1A0 (service makers) | latest | priority of the zero register |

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

- Tree map `operator[]` (0x14134D510, 0x1414F1420, 0x140D1AB10, 0x140A903A0): both callees static in the unit, and one variable for the node, set in
  both arms, with a single `return &pNode->tValue` at the end. With a return in each arm the address of the value is computed too early.
- Function-local static whose object starts on a multiple of 16: guard written out as in 0x14009A450, and the type itself `alignas(16)`.
- Array with inline storage, move constructor (0x1408C1080, 0x1405BB2C0): the size and the pointer in the body, the capacity word as one 64-bit constant,
  allocator with virtual functions.
- A moved-from pointer cleared before the next field is written: `Take()` in the initializer list (0x1406AC890).
- Any-manager case 0: an inline `Clone(memory, from)` with `if (!memory) return nullptr;` (0x14083B830).
- Two getters of the same record in a row (skill, then level): early returns in the first, nested ifs in the second make the second read the record
  again, with no barrier (0x1401174E0; the recorded 0x14011FEA0 uses one).
- A base-class pointer adjusted back by 8 declared straight after the first test, not where it is used (0x1404EFE40).
- `const bool` against plain `bool` for a local (0x140F69BA0); a local for a call argument changes the argument registers (0x140A60A00).
- Destructor with one local copy of the count pointer stops the late saving of registers (0x14054BB70).
- A default-instance pointer declared `static` moves the compare above the vtable store (0x1410F5730).
- Table insert behind an inlined `Insert` member gives the image's epilogue order (0x14108E770).
- New array entries: `if (nSize >= n) { reserve; construct in a loop }`, then one shared `nSize = n` (0x140B5FCA0).
- Tagged callable slot: test the low byte, not the 64-bit word (0x1414DF7F0).
- A callee whose volatile registers survive the call: its recorded body static and noinline in the unit (0x1400BD060, 0x1400B0EC0, 0x1410449D0).

Generators: `fl3.py` with `flush2.cpp` (averaging helpers), `ps1.py` (point searches), `t2.py` (first group), `pbm2.py` (message parsers), `b24.py`, `b41.py`,
`c42.py`, `c51.py` (first versions from twins), `open.py` (the list), in `docs/handoff/lane27`.
