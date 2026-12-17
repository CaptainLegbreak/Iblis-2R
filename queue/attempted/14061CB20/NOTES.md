
## 2r-mkh0 (esk), 2026-12-17 03:02:03

Baseline: 164 versus 162 bytes. Queue worker 1407C1620 is conservatively declared four-argument; generated loop sets RCX=self before call, while native does not set RCX there. Matched sibling 1407C1440 passes an actual ListHead* first argument and void* third argument, so neither self nor an omitted first formal is justified without the full callee. No dropped-argument metadata entry. Remaining polling/status/atomic16 destruction model retained; no invented callee clobber/body or ABI bypass. One baseline and fresh reproduction only. Compatibility: documented original image via guarded runner; recovered pages excluded.
