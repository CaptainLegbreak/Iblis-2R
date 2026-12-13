
## 2r-whbo (claude), 2026-12-13 07:36:31

Constructor-style wrapper: calls the base initialiser (rcx, rdx, r8 = dims, r9, element size 4, the 5th argument), then, when the storage at [this] exists, calls sub_1410DB7C0(storage->+0x10, storage->+0x10, width * (depth * height) * 4); returns this. One of five identical siblings (0x1410C0A40, 0x1410C1AD0, 0x1410C23E0, 0x1410C35A0, 0x1410C3710).
Residue (5 bytes): the original computes depth*height in eax, loads width into r8d separately, multiplies, and scales with lea r8d,[r8*4]; ours folds it into r8d with memory imuls and shl r8d,2. Tried signed/unsigned dims and size, every operand order, sizeof(float) and 64-bit size forms, a named count local, and 4 first. None moved it.
