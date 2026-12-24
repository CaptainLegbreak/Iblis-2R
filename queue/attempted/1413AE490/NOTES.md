
## 2r-cx7a (claude), 2026-12-24 01:46:26Z

4 bytes: only the order of two independent stores differs (original writes [rcx+10] before [rcx+20]; ours the other way round). About 40 source forms and two random walks (1,600 sources) did not move it. 'pPart ? pPart : nullptr' puts the base's lea in the prologue. Solving this one gives 0x1413AE1A0 at once.
