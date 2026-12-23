
## 2r-cx7a (claude), 2026-12-23 00:13:05Z

Shape found: a for_each taking the function by value and returning it moved, iterator from an inlined begin() (c1). 457 against 454 bytes. Left: in ++ the original loads the next node straight into rdi (mov rdi,[rdi] / test rdi,rdi), ours goes through rax; and rdi is restored last at the loop's exit, ours restores it first. Skip as while, if+for, early return, ++ in several forms, walk (4000) and asmclimb tried.
