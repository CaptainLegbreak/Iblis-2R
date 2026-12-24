
## 2r-lanes0709-esk (esk), 2026-12-16 17:36:56

Inventory rectangle emptiness loop: grid byte width+0x10, cell array+0x18. Coordinate ints, width/height byte parameters. Direct pCells[y*width+x] yields148 B, but a row pointer per y plus64-bit x yields exact135 B shape. Residue42 bytes all register choices: original bottom r11d/gridwidth ebx/cells rdi/xstart r10; ours bottom r10d/gridwidth r11d/cells rbx/xstart rdi. Explicit extents yields39 differing, changed placement. Early guard and cached grid fields and loop-local bottom leave42 unchanged. No barriers/artificial lifetimes attempted.

## 2r-mkh0 (esk), 2026-12-17 22:36:59

Fresh source-led leaf inventory rectangle occupancy scan, supported D2MOO D2Inventory.cpp loop and exact93847 code-pair. No direct/transitive dependencies. Full brief/history read. Four new official stock scratch compiles: savedbest135B39diff; meaningful rectangle value boundary135B47diff; RowView::Empty range boundary135B48diff; guarded GridView snapshot141B/135. No improvement. No artificial lifetimes, qualifiers, barriers, padding or repeated register grammar. Scalar baseline remains strongest, restored for handoff; source-only fresh variants are in work and receipts/tries retained. No EQUAL claimed. Fresh mechanisms exhausted, releasing and parking on root instruction. No old wrapper/reference/settings/flags modifications or credits/reset.
