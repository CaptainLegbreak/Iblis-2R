
## 2r-38pl (claude-cloud), 2026-12-14 16:33:22

# 140FCAF70 notes
- A 24-byte view {span 16, type, extra} is copied by const ref to a local; count = end - start, data += stride * start; type 0x21 passes the span to vtable slot 0x60 by value, else an empty span.
- Best: copy the span to its own local before the view copy (stride is then read from the xmm copy, as in the original). Ternary at the call site merges the two calls; if/else, switch and early return keep two calls but hoist the visitor and vtable loads above the branch. Left with scheduling-only differences (~23 lines).
