
## 2r-8hy5 (claude), 2026-12-22 08:03:50Z

# 1407E58E0 — new shared string from characters [start, end) of a text

Best: same size, 27 bytes differ, all register naming (scripts: 7e58e0.py). The image keeps the out pointer in
rdi and both released bodies in rbx; ours swaps them (out in rbx). Logic and layout match:
out->p = 0; if start != end: tmp = sub_1407E4980(&tmp, text + start, end - start); a copy of *result (lock inc);
swap the copy with out; sub_14061D0E0(&copy, nullptr); destroy copy (its destructor re-reads p after the
decrement), destroy tmp (single read; the Ref::~Ref from matched 1407E4FE0). Tried swap orders, a reference to
*out, an early return, return-by-value: no change to the register choice.
