# Lane 27 (chat 2r-l27b), Dec 23 and 24 2026

## 1. State (02:15 UTC, Dec 24)
172 functions submitted: the PopcornFX point searches (0x140F98CF0 to 0x140FAD600) and their averaging helpers (0x140FAE250 to 0x140FAF4A0), the
Battle.net and lobby message readers (protobuf lite parsers), and since 19:15 UTC functions close to a solved one all over the image, written in
batches of 7 to 13 first versions (about 280 written). Nothing claimed.

How the batches work: `open.py` lists every open function with the most similar matched one (about 10,300 are untried). Read the disassembly beside
the twin's source, write a first version of each from the twin (`gen/b24.py` to `b44.py` show it: `tw(twin, new, (old text, new text), ...)`), compile
and compare them all with `all.sh`, then change the close ones together. About four in ten are equal at the first or second try when the likeness is
0.6 or more.

## 2. Given back, and the exact difference
| function | difference |
|---|---|
| 0x140FAB3C0, 0x140FAAEE0 | one `imul`: the image overwrites the element index, ours the stride. In the recorded 0x140FA8B00 an unrolled `+=` against a loop switches this; it doesn't here |
| 0x140FAA190 | the image spills the grid pointer, ours keeps it in r13 |
| 0x140F994B0 | operand order in the square root step, rbp and r14 swapped for the sink |
| 0x140F99010, 0x140FACDF0 | a few registers, one operand order. Worth another try with the forms in section 3 |
| 0x140FADE80 (four ints), 0x140FADF40 (three ints) | average of a sum: four: weight in xmm2 and inverse in xmm1, ours one lower; three: the image converts y, z, then x and stores all three at the end |
| 0x141331FE0 | equal with `lane27/checker/ltcg-table-pad.patch` (padding before a jump table) |
| 0x141199460, 0x14119C080 | the caller drops argument tag_size of 0x14119E350; a constant stand-in would free the first |
| 0x14120E660, 0x1412103B0 | two dropped arguments of 0x14120FBD0 |
| 0x141142980, 0x14114CE60, 0x14121C6E0, 0x140E2C530, 0x140E2C5A0, 0x140E2C840, 0x140E2C8B0, 0x140ED2170, 0x1407946E0 | see the release notes in history |

Close, sources in the shared folder under `d2r/lane27/work` (best file, instructions off):

| function | file | difference |
|---|---|---|
| 0x14005CF80 | xh6.cpp | 1: `and [rdi+10h],rbp` one place early. Inlined by many |
| 0x1401BFDE0, 0x1401C0000 | f.cpp | register of one sum (eax, ours ecx), operand order in two `lea` |
| 0x1412FC930 | x201.cpp | the null result of the block's `new` isn't folded; one load early |
| 0x1412C7330, 0x1412A57C0 | g1.cpp | code equal as a compiler-made deleting destructor (`thunk vdtor:`) of a class derived from std::exception, but the base's own destructor 0x140A9F060 was built without /EH and then differs |
| 0x14110D830 | b.cpp | 1: the first read's temporary isn't stored |
| 0x140F5BB50 | a.cpp | order of two stores |
| 0x14007BF60 | b.cpp | allocator call goes through r9 instead of rax |
| 0x14074B390 | f.cpp | order of the captured values against the first pool call |
| 0x140B53740 | d.cpp | `setne` instead of a branch over `xor` |
| 0x1403C8C40 | a.cpp | one compare before a store instead of after |
| 0x140488EE0, 0x14134B330, 0x140BB3B20, 0x14090E0B0, 0x14029D9F0, 0x140CFD640, 0x140FBBE50, 0x140794B10, 0x14103B970, 0x14090AEB0, 0x14090AEB0, 0x1401F4F40, 0x1408A1840, 0x1409C3C10, 0x14079AF10, 0x14103E170 | | registers |
| 0x140698C60, 0x140BA7190, 0x140ACD460, 0x1403CFC90, 0x1414575B0, 0x1407A35D0, 0x140CFC4B0, 0x140C9D6F0, 0x140BDC930, 0x14079E410 | | registers or order, 5 to 30 instructions |

Close ones added on Dec 24 (same folder; "a/b" is changed instructions with registers ignored / counted):

| function | file | difference |
|---|---|---|
| 0x140C98990, 0x1410C3D90, 0x1410C3C40, 0x14145AD60 (tree map insert that returns node and flag) | c.cpp, 0x14145AD60 b.cpp | 0/26: result pointer (r14 in the image) and child slot (rsi) swapped. 0x1407AFE90 is the same function with another key (0x140A170C0, 0x140A35A30 and 0x1410E06A0 too, but they are library code), not written |
| 0x1409ED590 | d.cpp | the same tree with a pair key: the found node stays in rax, ours in r11 |
| 0x140BEE500 | d.cpp | 1: a string's data pointer stored before the zeros above it |
| 0x140E64C50 | f.cpp | 0/72: the image reads the other object's flags first |
| 0x14066B4D0 | q1.cpp | 1: `lea rcx` one store early, after the zeroing |
| 0x1403D9AB0 | c.cpp | 3/35: r14 and r15 |
| 0x140CBA7E0 | c.cpp | 0/12: the table pointer in rax, the offset in rcx, ours the other way |
| 0x1412C6A50 | b.cpp, a.cpp | the image reads the state pointer again into rcx after `lock xadd` |
| 0x140AA1A90 | c.cpp | 3: the tagged pointer in rdx, ours rcx |
| 0x140AA3D00 | b.cpp | 6: the zero is made at the entry and used for `edx = 1` |
| 0x1408C1510 | b.cpp | second loop keeps r8d and rdx, ours edx and rax |
| 0x14050C6A0 | n.cpp | the move loop runs with a pointer to +8 of the source |
| 0x140BBF300 | a.cpp | 64.0f in xmm6, 2^63 in xmm7, ours the other way |
| 0x14147EB00 | b.cpp | three-way compare of 16-bit text: `test eax` after `xor eax` stays in the image |
| 0x1401A1030, 0x140437020, 0x14018E820, 0x140B53C30, 0x1401F2320, 0x1405CBAA0, 0x140E80E20, 0x1412B97D0, 0x140771C40, 0x140C843B0, 0x140777760, 0x14029BE40, 0x140760870, 0x1408C1D00, 0x1405897B0, 0x140773A90, 0x1401384E0, 0x1408AF430, 0x1402AF1D0, 0x1405BB290, 0x140FC04F0, 0x14077B3B0, 0x140C063F0 | latest letter | registers or order |
| 0x1404DA9D0, 0x140853740, 0x1405587B0, 0x1408849C0, 0x140853940, 0x140558290 (string any manager, 504 bytes each) | E.cpp or a.cpp | 3 bytes: value pointer of case 3 in rcx, ours rax |
| 0x14128B320, 0x141288E20, 0x141288B40, 0x14128CBE0, 0x141289100, 0x1412896C0, 0x141292A20, 0x14128AFF0, 0x141290B40, 0x14131EB60 (service makers) | latest | priority of the zero register |

Unused argument candidates: 0x140951200 args 3 and 4 (caller 0x1408D62B0), 0x1403F79D0 arg 4 (0x1403F7D10), 0x140B911F0 args 3 and 4 (0x1412BF980),
0x1401C2990 arg 4 (0x1401C8E40, otherwise equal), 0x14054D670 arg 0 (0x14054C350), 0x1404CC430 arg 1 (0x1404C7340), 0x1404CD580 arg 0 (0x1404C7E00),
0x14079E170 arg 2 (0x14079DF80), 0x1407A6930 arg 2 (0x14079D7E0), 0x14086B3A0 arg 0 (0x14086B700), 0x140861A90 and 0x140862330 arg 1 (0x140861580,
0x140861750), 0x141323E00 args 1 and 6 (0x141300970).

A form without volatile for the repeated string readers: `ElementAt(i)` that returns the element pointer from an inline function reading `size` and
`elements` afresh. Equal on the recorded 0x14120EE20, which has a volatile read; 0x141191FA0, 0x14112EF30 and 0x1406D5990 look like the same case.

## 3. PopcornFX containers of points: what made them equal
- `// iblis: fp:fast` for nearly all (a bare `ucomiss` and `je`, no `jp`). 0x140F999B0 and 0x140F994B0 are fp:precise.
- Small callees (0x140FA6250, 0x140FA6270, 0x140F9E3B0, 0x140FAF650, 0x140FAF670, 0x1408D2620, 0x1408D2660, 0x140ED8840, 0x140ED8890, 0x140FADE70) go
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
- A map's `*Get(key) = Entry(kind, a, b)` under c++17 with a real constructor and move assignment gives the image's store order and home slots (0x141311110);
  the entry's default constructor has to be `= default` so that the new node is zeroed first.
- A move constructor that swaps with an empty object, against one that copies and clears, decides whether a zero is kept in a register (0x1412FC930).
- Free through an inline helper that takes the pointer (`FreeText(p)`) loads the pointer before the allocator call.
- A string view's members copied one by one (constructor `p(..), n(..)`) fix registers in copy constructors.
- An element moved member by member needs its constructor written out; the compiler's own copies it in 16 and 8 byte pieces.
- `sar`, `cmovs` in max: `return a < b ? b : a;` by const reference with `Max(nRequired, 8)`.
- A load through a local (`Object* const p = tEntry.pObject;`) removes a second read after a locked decrement (0x1407B0610).
- Game skill functions: the missing `lea rdx` before 0x14074FB60 is its dropped argument; the checker handles it, so 1 line in the comparison is equal.
- `__std_terminate` in the unwind data: a noexcept function inlined around a call that may throw; the callee is declared `noexcept(false)`.

- Tree map `operator[]` (0x1412C5FA0, 0x141462DF0, 0x140C97E40, 0x140A16670): both callees static in the unit, and one variable for the node, set in
  both arms, with a single `return &pNode->tValue` at the end. With a return in each arm the address of the value is computed too early.
- Function-local static whose object starts on a multiple of 16: guard written out as in 0x140089D50, and the type itself `alignas(16)`.
- Array with inline storage, move constructor (0x14084FB80, 0x14054C7F0): the size and the pointer in the body, the capacity word as one 64-bit constant,
  allocator with virtual functions.
- A moved-from pointer cleared before the next field is written: `Take()` in the initializer list (0x14063D0D0).
- Any-manager case 0: an inline `Clone(memory, from)` with `if (!memory) return nullptr;` (0x1407CA670).
- Two getters of the same record in a row (skill, then level): early returns in the first, nested ifs in the second make the second read the record
  again, with no barrier (0x1400F64D0; the recorded 0x1400FF030 uses one).
- A base-class pointer adjusted back by 8 declared straight after the first test, not where it is used (0x1404A2E40).
- `const bool` against plain `bool` for a local (0x140EE5870); a local for a call argument changes the argument registers (0x1409EDCC0).
- Destructor with one local copy of the count pointer stops the late saving of registers (0x1404DD350).
- A default-instance pointer declared `static` moves the compare above the vtable store (0x1410713C0).
- Table insert behind an inlined `Insert` member gives the image's epilogue order (0x14100A4A0).
- New array entries: `if (nSize >= n) { reserve; construct in a loop }`, then one shared `nSize = n` (0x140AE5D40).
- Tagged callable slot: test the low byte, not the 64-bit word (0x1414511C0).
- A callee whose volatile registers survive the call: its recorded body static and noinline in the unit (0x1400A60F0, 0x1400A00B0, 0x140FC0700).

Generators: `fl3.py` with `flush2.cpp` (averaging helpers), `ps1.py` (point searches), `t2.py` (first group), `pbm2.py` (message parsers), `b24.py`, `b41.py`,
`c42.py`, `c51.py` (first versions from twins), `open.py` (the list), in `docs/handoff/lane27`.
