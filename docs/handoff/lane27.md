# Lane 27 (chat 2r-l27b), Dec 23 2026

## 1. State (15:35 UTC)
62 functions submitted: the PopcornFX point searches (0x14101CFC0 to 0x1410318D0) and their averaging helpers (0x141032520 to 0x141033770), and the
Battle.net and lobby message readers (protobuf lite parsers). Nothing claimed.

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

Unused argument candidates: 0x1409C3E50 args 3 and 4 (caller 0x140947BE0), 0x140443020 arg 4 (0x140443360), 0x140C0BEC0 args 3 and 4 (0x141346670).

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

Generators: `fl3.py` with `flush2.cpp` (averaging helpers), `ps1.py` (point searches), `t2.py` (first group), `pbm2.py` (message parsers), in
`docs/handoff/lane27`.
