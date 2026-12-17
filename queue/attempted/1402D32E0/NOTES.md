
## 2r-mkh0 (esk), 2026-12-17 04:26:57

Known sibling2D3390 gate reproduced180/164B: original incoming second pointer conservatively saved across2D1030 and passed to2D1180, while native restores noRDX before latter, so full unused/dropped second formal unresolved. This variant forwards converter intresult into argument9 and recordWORD+4 into argument8 (sibling reversed these widths). No repeated search or invented ABI; one faithful compile, actual callee bodies stillunknown. Original guarded image, recovered pages excluded.
