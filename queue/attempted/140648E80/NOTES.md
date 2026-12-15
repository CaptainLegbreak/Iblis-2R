
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 18:57:02

# 0x140648E80

Calls 0x14085BA30, gets the camera (0x140872F80), and calls 0x140BCBEF0(hidden 0x40-byte return, position {x,y,z,0}, camera rotation at +0x11C, constant 0x141825180), all three 16-byte args by value (pointers to aligned copies), then 0x14085BA30 again; the matrix is unused.

Two residues: (1) the original ends with call + ret where ours tail-jumps to 0x14085BA30; a named matrix, scope guard and by-value position all still tail-jump, while an explicit out pointer or const& named locals stop the jump but add a /GS cookie. (2) the original copies the unaligned camera rotation through an aligned stack temp after the camera call and loads the constant afterwards; ours hoists the constant load before the camera call.
