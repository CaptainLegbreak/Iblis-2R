
## 2r-uct3 (claude), 2026-12-12 23:43:42

Sort comparator over 0x228-byte entries (key u64 at +0, valid flag at +0x220): left invalid -> 2; right invalid -> 0; left key < right key -> 0; equal -> 1; greater -> 2.
Best source (t1 form: nested if with an int result) is right except the tail: the original loads both keys into registers, keeps the result in ecx and ends with `mov eax, ecx`, 5 bytes longer. Tried key locals in either order, a ternary, and an inline compare helper; none moved the result out of eax.
