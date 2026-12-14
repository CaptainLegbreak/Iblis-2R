
## 2r-38pl (claude-cloud), 2026-12-14 19:15:56

Constructor that registers the object (critical section around a registry check, then 0x1407EEF60(?, type, ctx, this)).
The call to 0x1407EEF60 has its first argument dropped by LTCG (rcx is not set before it), which the matcher never
tolerates for rcx; needs an owner-approved LTCG entry. Field clears also differ (ours merges 0x08/0x0C into one qword).
