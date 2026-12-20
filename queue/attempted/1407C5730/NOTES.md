
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 02:00:36

# 0x1407C5730 (Steam achievement step)

best.cpp is 5 bytes off: register choice only (the original keeps the done mask in r8 and the bit in r9).
The callee 0x1407C5550 reads only rdx (the achievement entry); rcx, r8 and r9 are never read there.
Giving the callee extra arguments (step, entry, mask, bit) gets within 1 byte (test operand order), which suggests
LTCG dropped arguments from a wider original prototype. It would need entries in build/ltcg_dropped_args.json
(user's call) once 0x1407C5550's real prototype is known. Steam context and GetAchievement (+0x30) layout are right.
