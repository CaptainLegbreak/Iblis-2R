
## 2r-38pl (claude-cloud), 2026-12-14 19:09:50

- Hash lookup (murmur fmix64 of the int key over g_1419EB810/g_1419EB808); on a hit it calls 0x14019B180 with
  rdx = &key and rcx left as the bucket index: LTCG dropped that callee's first argument (its `this`), which the
  matcher never tolerates for rcx. Not tried for that reason.
Tried: the source in candidate.cpp matches everything except the `lea rcx, [map]` before the call to 0x14019B180, which LTCG
dropped in the original (rcx still holds the bucket index there). Needs an owner-approved LTCG entry for 0x14019B180 arg 0 (rcx),
which the matcher does not tolerate, so this stays unmatched until the owner decides.
