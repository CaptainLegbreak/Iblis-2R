
## 2r-cl07 (claude), 2026-12-22 04:44:14Z

Not written: two of its callees are still open (0x1406EBF80, which returns the object it starts from, and 0x1406E5560, the final call). Shape: an rbp frame with a meta_any-like local (operation table 0x140087430-style manager, storage, node from 0x1406E7860), swapped with a second any through 0x1401AE050 (see 0x140545B90's BasicAny for the swap and manager shapes), a destroy hook at node+0x90 called on the instance (ops 4 then 2), then 0x1406E5560(&local, r8 argument, &first stack argument).
