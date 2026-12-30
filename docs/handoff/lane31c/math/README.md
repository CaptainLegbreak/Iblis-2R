# Stream functions that are a few bytes off (lane 31c, 2026-12-30)

All seven are the right size and shape; each file compiles as it stands.

- 0x140E44AA0, 0x140E44D50 (3 floats): one place left. The original loads the constant at 0x1415E6C30 and adds x to it, ours copies x and adds the constant from memory. Operand order, reference or value tables, the three loop forms, C++17 and one empty loop at every position change nothing.
- 0x140E39BA0, 0x140E39DF0, 0x140E39CE0, 0x140E39F20 (1 float): one place left. The original loads the count into r8d before the stride is compared and uses it on both paths, ours loads it on each path. The count as 64 bits gives eax and a copy instead.
- 0x140E36BF0 (1 float, cube root): with C++17 every instruction is right and the frame is 16 bytes too big; without it the frame is right and two registers differ (r11, r10 for r10, r8).
