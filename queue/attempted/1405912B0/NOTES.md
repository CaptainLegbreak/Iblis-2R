
## 2r-l17k (claude), 2026-12-22 08:39:04Z

## Lane 17, 2026-12-22
Three instructions differ, same size (273): after the second call the image loads the control block into rdx for the release, ours into rcx. Everything else is byte-equal.
The lock loop is solved: `int nCount; do { nCount = nUses.load(); if (nCount == 0) return false; } while (!nUses.compare_exchange_strong(nCount, nCount + 1)); return true;` on std::atomic<int>. The re-read each pass and the address-taken count also give the image's home slot 2 for rbx.
A failed lock must return before the release (no RAII object). Tried for rcx/rdx: release as member, static with reference, split weak release, local reused from the lock, 1,000 generated edits.
