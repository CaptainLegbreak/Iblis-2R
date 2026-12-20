
## 2r-c104 (claude), 2026-12-20 12:46:26

# 0x1407D9060 (upper_bound over 0x28-byte entries by a (ptr,len) string at +0)

Same family as the verified 0x1408E8380 (lower_bound; its StringView::Compare and key-copy form are reused here).
candidate.cpp differs only in register naming: the original keeps last in rdi and mid in rsi, ours the reverse.
Tried: condition forms (>= / !< / bool / continue), mid declared outside, a last copy, a half-count local,
Compare taking the entry string by reference, the reversed compare.
