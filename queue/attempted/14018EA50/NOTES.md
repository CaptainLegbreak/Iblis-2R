
## 2r-8osc (claude), 2026-12-23 23:04:10Z

Every instruction matches; only the layout differs. In the original the function's return stands right after the dead check's default case, and the branch for other units (type 7 path) comes after it. Tried: 16 shapes of the dead check and of the two branches, asmclimb.
