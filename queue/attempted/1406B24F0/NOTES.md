
## 2r-7a4c (claude), 2026-12-14 00:47:43

# 1406B24F0

Same widget as 1401EEFF0: entry from p90->sub_140667990, then either pSource->sub_140667940() (when bUseSource)
or the stored entry at +0x70; returns target.nExtra <= entry.nExtra as a bool held in dil.

candidate.cpp is 108 bytes against 118. Matches the bool-in-dil, the cmovle and the else-branch movups.
Open difference: in the source branch the original returns into its own temp (rsp+0x30) and copies
+0x38/+0x3C into the entry temp (+0x28/+0x2C); ours returns straight into the entry temp, so the copy
collapses. Next try: keep the returned Entry in its own local and copy nValue and nExtra separately
without reusing the same storage, or a whole-struct copy with the pOwner field dead.
Stopped early because matching moved to another chat; not proven unmatchable.
