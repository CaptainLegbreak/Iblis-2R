# 140EDE820

Twin 140F47750 (138 B) with different vtables and trailing fields at +0x60..+0xd0. Original order is exactly the source order in twin: n08,n0C (edx), vt1 pair, n10,p20, vt2 pair, b28,n2C=1,n30, vt3 pair, p50,n58=-1,n60(+0x60, 4-byte gap at +0x5c), then b0..d0. Plain source merges n08+n0C and n2C+n30 into qword stores and hoists n2C=1 (96 B). Volatile stops merging but changes zero register to r8d and hoists vtable loads (143 B, first diff +0x6); ReadWriteBarrier keeps source order but still uses r8d and hoists lea above n08/n0C (first diff +0xe). Need edx as zero register and the first vtable lea after the zero pair.

## 2r-twin4 (claude), 2026-12-21 19:29:52Z

# 140EDE820

Twin 140F47750 (138 B) with different vtables and trailing fields at +0x60..+0xd0. Original order is exactly the source order in twin: n08,n0C (edx), vt1 pair, n10,p20, vt2 pair, b28,n2C=1,n30, vt3 pair, p50,n58=-1,n60(+0x60, 4-byte gap at +0x5c), then b0..d0. Plain source merges n08+n0C and n2C+n30 into qword stores and hoists n2C=1 (96 B). Volatile stops merging but changes zero register to r8d and hoists vtable loads (143 B, first diff +0x6); ReadWriteBarrier keeps source order but still uses r8d and hoists lea above n08/n0C (first diff +0xe). Need edx as zero register and the first vtable lea after the zero pair.
