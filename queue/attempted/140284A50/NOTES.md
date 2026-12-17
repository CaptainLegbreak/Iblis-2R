
## 2r-lanes0709-esk (esk), 2026-12-16 17:36:56

Inventory rectangle emptiness loop: grid byte width+0x10, cell array+0x18. Coordinate ints, width/height byte parameters. Direct pCells[y*width+x] yields148 B, but a row pointer per y plus64-bit x yields exact135 B shape. Residue42 bytes all register choices: original bottom r11d/gridwidth ebx/cells rdi/xstart r10; ours bottom r10d/gridwidth r11d/cells rbx/xstart rdi. Explicit extents yields39 differing, changed placement. Early guard and cached grid fields and loop-local bottom leave42 unchanged. No barriers/artificial lifetimes attempted.
