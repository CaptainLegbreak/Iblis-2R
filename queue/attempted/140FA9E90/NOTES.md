
## 2r-l7c7 (claude-cloud7), 2026-12-20 00:03:56

## 2r-l7c7, 2026-12-20
Constructor (returns this): vtable 0x1417B7D10; zero +8/+0xC; four 0x18-byte groups at 0x10 {qword, qword, dword,
dword} zeroed; +0x7C = g_141F64F2C (axis index), +0x78 = 0, +0x70 = 0 (stored in that order); +0x80 = the 12-byte
row g_141D269A0[index] (movsd + dword); 0x8C..0xBB zeroed (one movups + four qwords, a merged aggregate clear) and
+0xBC = 1.0f.
Open: MSVC merges each pair of adjacent dword zero stores into one qword in every form tried (ctor init lists,
member constructors, plain assignments, float fields); the original keeps them as separate dword stores, with the
+8/+0xC stores before the vtable store. Placement new also adds a null test, so write it as a plain function.
