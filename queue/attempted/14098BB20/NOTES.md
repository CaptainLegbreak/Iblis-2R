
## 2r-6yyw (claude), 2026-12-22 13:37:45Z

# 0x14098BB20 table of 15 records constructor: near miss (every store right, loop unrolled differently)

Each 0x60-byte record gets a 4x4 matrix with rows (1,0,0,0) (0,0,1,0) (0,1,0,0) (0,0,0,1) (Y and Z swapped), a
zero vector at +0x40 and the (100, 100, 0, 0) vector from 0x141822EF0 at +0x50; the count at +0x5A0 is set to 0
first. Our compiler produces exactly the original's merged stores per record (qword 1.0f/0 pairs, dword zeros,
movups for the vectors).

What's left: loop shape. The original unrolls the 15-record loop by 5 (3 trips, rcx += 0x1E0, constant vector
loaded once into xmm1). Ours either unrolls fully (index or range loop, 1439 bytes, reloading the vector each
record) or not at all (pointer loop, 114 bytes). Tried: inline Init() over an index loop, a forceinline record
constructor (array member), a range-for, a 64-bit index, the vector passed in from a local.
