# 0x140A02E70

Adds a triangle to one of two meshes (index capped at 1, 0x30 bytes each from +0x18): does nothing once an error is set (+8); mode (+0x10) other than 1 sets error 6; otherwise adds the three 16.16 points rounded to whole units through 0x140A029F0 (each returns its vertex index), then the triangle through 0x140A02B40; the first non-zero result is stored as the error.
