
## 2r-l34k (claude), 2026-12-31 02:10:45Z

2r-l34k, 2026-12-31: one source shape does all six (0x1408C7300, 0x1408C78E0, 0x1408C8310, 0x1408C8A60, 0x1408C9360, 0x1408C9AB0): only the
offsets change (the flag byte at +0x1E0, +0x4A0, +0x488, +0x4A0, +0x208, +0x380; the value 0xB0 after it, the source 0xB8 after it, the id behind
the source: 0x80 bytes with 0x1408CAEC0, 0x70 with 0x1408CB060). Four instructions are left.
- What got the rest: the two GetType() calls written out in the function (as an inline function with references they cost a
  register), and **one shared `Apply` call through a conditional expression** (`return Take(...) ? Apply(...) : false;`): every form with
  `if`s copies the call into each branch.
- Open 1: the image computes `&tSource` (`lea r8`) at the end of both ways into the test of the value, ours once after them.
- Open 2: the image has one `xor al, al` at the very end for all four refusals, ours a second `xor eax, eax` for the conditional's.
