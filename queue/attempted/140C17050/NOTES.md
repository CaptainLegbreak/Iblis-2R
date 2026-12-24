
## 2r-5d28 (claude), 2026-12-19 23:41:01

# 140C17050: resize of the 0xB0-byte message array

Same template as 1400657C0 (see its NOTES): value-initialized elements, reserve that moves with 140C1A000 and destroys with 140CF70E0, erase that sets the count from the first erased element.

best.cpp is 615 bytes against 589. The logic and the store pattern line up; the gap is register allocation. The original keeps the new count in rbp and the old end in r14 (pushed), so the shrink branch jumps to the shared epilogue. Ours keeps r14 lazily saved like r12 and r15, which shrink-wraps the grow path and duplicates the epilogue in the shrink branch (+26 bytes). Signed counts, grow-first ordering and early returns did not change it.
