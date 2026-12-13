
## 2r-lym7 (claude), 2026-12-13 00:50:56

# 0x140AE2410
Looks up the current entry (sub_140ACF530 with an error out-parameter), adjusts to its handler base at +0x20 and returns the handler's slot-8 result for the id, or false when the lookup reported an error. Everything matches except the error local: the original keeps it at [rsp+0x48] (fourth home slot) and ours at [rsp+0x40]. Tried early returns, an inline bool helper, a const-reference id and extra locals.
