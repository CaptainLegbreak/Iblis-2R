
## 2r-whbo (claude), 2026-12-12 06:53:33

Same shape as 0x1400875F0: returns a copy built by base then derived constructors. Base vtable 0x141717548 is stored,
16 bytes are copied with movups, then derived vtable 0x141812D00 is stored. MSVC drops the dead base-vtable store whether
the stores are written by hand or the classes are real ones with an implicit copy ctor (Derived::Clone returning *this).
Likely LTCG: the base copy ctor is out of line in another file and was inlined at link time with no dead-store pass after it.
