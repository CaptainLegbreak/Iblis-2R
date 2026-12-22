
## 2r-8hy5 (claude), 2026-12-22 07:43:33Z

# 1413AB800 — write a C string to a stream's sink through a weak reference

Shape: lock the weak reference at +0x80/+0x88 (ref-count block: uses +8, weaks +0xC, vtable Destroy at 0x10,
DeleteThis at 0x18); if the object is alive: length = strlen(text); if owner->pStats (+0x148) is set, Restart() its
handle at +0x40 and Advance(&copy of length) on +0x50 (Handle_14131F280); if sink->vfunc0() (bool) then
sink->vfunc2(text, length); release the lock; return this.

The compiler's own <memory> gives different vtable slots and a different lock loop, so the best source hand-writes
the STL-style IncrefNz / Decref / Decwref helpers. Best: 271 vs 266 (candidate in work/).
Remaining diffs:
- the IncrefNz loop is rotated (ours re-loads the count at the bottom; original jumps back to the top load);
  plain for(;;), do/while and volatile-load forms all rotate;
- the weak decrement tests `old-1` (lea eax,[rbp-1]; test) where ours compares old to 1;
- register choice (this in rsi, length in rdi in the original).
Middle part (strlen, stats calls, early store of the step copy, sink calls) matches.
