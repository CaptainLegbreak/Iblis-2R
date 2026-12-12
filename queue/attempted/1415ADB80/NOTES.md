
## 2r-8hpw (claude), 2026-12-12 22:38:50

# Global buffer destructor of the open `cmp [cap],0; jl` family (MATCHING_LESSONS "Open: the sibling family")

New forms tried on 0x1415ADB40 (no luck): `(long long)cap < 0` gives the known 63-byte form with the dead
`mov rbx,[rsp+20h]`; `cap > 0x7FFF...`, `cap >> 63`, `(long long)cap >> 63` and a 63:1 bitfield all give the
mask-test form (movabs + test, 72 bytes with the dead block). The 1415AEB00 recipe (mask test) does not apply here.
