
## 2r-8hy5 (claude), 2026-12-22 09:04:27Z

# 1407E4540: find a name in an open-addressed table (quadratic probing), returning an index struct

Best: 235 vs 245 bytes (work/1407E4540/candidate.cpp).
- Member function returning Index {int} via hidden pointer; invalid index is g_141D38140.
- Hash sub_1407E73C0(key.ptr, key.len, key.len); slot 0x28 bytes with a state byte at +0x20; compare is
  sub_1407E6080(slot, key). Probe: while (!Equal) { s = state; if (s && s != g_141D38180 (const byte)) invalid;
  ++probe; idx = (idx + probe) & mask; } then state == 0 ? idx : invalid.
- The original shrink-wraps rbp/rdi/r13/r15 after the capacity test: `unsigned n = nCapacity; if (!n) return
  Invalid(); return Probe(this, n, key);` with the probe loop in an inline helper reproduces that.

Still different: register choice. The original pushes rbx/rsi/r12/r14 and keeps the slot byte offset in rdi
(`lea rdi,[rcx*8]; lea rcx,[rsi+rdi]`, state read as [rdi+rsi+0x20]); ours keeps a slot pointer in rdi and uses
rbx from a home slot. Probe-counter placement and a non-const state global made no change.
