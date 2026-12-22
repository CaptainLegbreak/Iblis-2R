
## 2r-9ydx (claude), 2026-12-22 08:04:10Z

# 1403D07D0: adds a unit's id to the id vector at game+0x18FC0 once, sets flag 0x20000, clears stat 210
- Everything is understood; block structure left. The original keeps the search loop's exit and the `p != End()` test apart
  (`lea rcx,[pData+n*4]` computed twice, `cmp rdx,rcx` after the loop); with any `find` written as a loop, or std::find, ours threads the
  "found" exit straight to the found path. A bool result kept in a local (`bAdded = !Has(...)`) stops the threading but then loses the
  stale flags register (`bts r9d,11h`) on the found path.
- `id` has to be a block-scoped local that ends before SetStat, or the tail call is lost. The push is `pData[n] = i < n ? pData[i] : v`.
