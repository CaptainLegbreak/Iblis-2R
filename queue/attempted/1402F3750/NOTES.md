
## 2r-l38k (claude), 2026-12-31 03:00:50Z

2r-l38k, 2026-12-31. Near source: docs/handoff/lane38b/1402F3750.near.cpp. Everything is equal except one spot: the original keeps `cmp ; je ; mov [slot],0` for "another skill than before: start over with the hand", ours becomes a cmov. A volatile store there gives equal bytes, but it can't be justified, so it was not used. Also tried: `switch` on the comparison (4 instructions off), placement new of a one-member struct (3 off), a 20 minute permuter run.
