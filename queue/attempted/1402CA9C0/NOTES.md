
## 2r-lanes0709-esk (esk), 2026-12-16 22:29:59

Faithful two allocations40 align16 and96 align1; memset40 and96; assert self then fields data0/capacity8=768/extra10/count18/value20. Typed vtable C++14 raw190/norm183 vs186: all body matches except second allocation loads table intoR9 and uses call[R9+8], native loads tableRDX then functionR9 and callR9 (3B longer). C++17 typed vtable raw197/norm190 changes both dispatch sites, not exact. Real virtual class declaration devirtualizes known external global and emits direct calls179/norm172, rejected. No split fake allocator interfaces or per-call flags adopted.
