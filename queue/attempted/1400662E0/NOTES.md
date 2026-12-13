
## 2r-djd1 (claude-cloud-l3), 2026-12-13 11:26:03

# 0x1400662E0 (lane 2r-djd1)

`static Holder s; Sleep(1);` where Holder is one pointer, zeroed in its ctor, whose dtor frees it through the
allocator (sub_140BB4BD0()->Free); the atexit thunk at 0x1415B9920 is that dtor. With match.py's PGO layout ours is
93 vs 104 bytes: the only missing piece is the explicit `mov qword ptr [0x142067AE0], 0` inside the guard. Our
compiler drops the zero store into the zero-filled static every way I spelled it (member init, body assignment,
reinterpret_cast store, volatile member, out-of-line ctor, memset). Likely needs the ctor in another unit or an
LTCG difference.
