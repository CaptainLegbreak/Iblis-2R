# Notes

## 2026-12-14 — type-id dispatch family 0x1405CA100..0x1405CA700 (7 x 139 B)
These seven are near-identical siblings of one templated dispatch function.
Blockers for a fresh chat: no Iblis-Codex twin, no D2MOO reference, and no
verified function anywhere calls either callee (0x1405DFBC0 or 0x1401B4F60) —
so there is no existing source idiom to template from.

What is known from the verified tree: 0x1405DFBC0 is a templated type_index
(`static int id = g_141F6C978++;`). The family does a slot-0 virtual call on
its first argument, compares a stored type id against a freshly generated one,
conditionally makes a second virtual call, then tail-calls 0x1401B4F60 with the
result plus the remaining three arguments. That shape is a type-checked
downcast / visitor. 0x1401B4F60 is unverified, so its prototype is open; it
walks a list via two pointer fields on its first argument. Reconstruction needs
`// iblis: std:c++17` (virtual-call load order) and the exact local struct the
first virtual call fills. Best handed to a lane that has a reference for this
idiom (EnTT-style or Blizzard's own RTTI).

## 2026-12-14 — CRT/runtime residue in the 0x141xxxxxx band is not C++-matchable
The smallest leftover functions here (e.g. 0x141575380/0x141575390 bare `ret`,
0x140001000 emms stub, 0x14156B610/0x141570478 byte getters, the 0x1415829xx
ftell thunks) sit in the MSVC runtime region. Concrete proof for the `ret`
stubs: an empty `void f(){}` compiles under the project flags to a 3-byte
`ret 0`, while the image body is a 1-byte `ret`, so no empty C++ body can
reproduce it. The getters want `movzx`, not the plain 8-bit move the image has.
Treat this whole band as library/asm residue unless the owner identifies a
source form; recommend the survey exclude it from the queue.

## 2026-12-16 — Arxan code the survey missed; IPRA stubs in match.py
- 0x1400A01D0 (524 B, 82 callers): after its switch, several cases call the protected 0x140179E00 and run into Arxan
  junk (rdtsc, opaque jumps, `mov bl,bl`). Released untried; it should be state `protected`.
- 0x1407408A0 (protobuf ByteSize) matches instruction for instruction, but only with the middleware helper
  0x140A6CFB0 defined `static __declspec(noinline)` in the unit (LTCG keeps r8-r11 live across it), and match.py then
  compares that helper, which differs only by an rsi/rdi swap. Letting a unit mark such a definition "register
  allocation stub, not compared" would verify it, and likely other protobuf ByteSize/Serialize functions.
