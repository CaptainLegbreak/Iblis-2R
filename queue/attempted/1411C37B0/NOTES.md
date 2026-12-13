
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 11:52:55

# 1411C37B0 (lane 4)
Same family as 1411A1F30 and 1411BCB30 (two 0x1407245B0 string clears first). Same one-byte miss: the callee-saved register goes to rcx home [rsp+0x30] in ours and rdx home [rsp+0x38] in the original. The originals never use rcx home here; likely LTCG inlining of an out-of-line ClearFallback. Solving one solves all three.
