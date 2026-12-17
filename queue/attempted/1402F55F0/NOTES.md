
## 2r-lanes0709-esk (esk), 2026-12-16 17:45:48

Game coordinate lookup: signed DX/DY expanded by2 away fromzero,9x9 table1730740 maps adjusted coordinate to index; -1=>0. Secondary tables1642230 rowwidth2 for type>=4,1642580 rowwidth4 otherwise. Typed2D arrays reproduce imagebase-relative addressing automatically. Baseline126 B. Widening fifth argument for array indexing before coordinates yields144 B, original145 B. Index signed64/decrement and int32-table-index then widened row both144 B. Original preserves nX inrbx, type inr11, imagebase r8; candidate preserves nX rdi and imagebase rcx with load later. No barriers or fake uses tried. Eight total compiles; near source retained.
