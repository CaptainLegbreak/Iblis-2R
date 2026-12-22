
## 2r-7a4c (claude), 2026-12-22 11:27:40Z

# 0x14033EE50 notes

Player message step (PlrMsg.cpp in build 93847, paired by caller vote): asserts the unit exists and is
not type 5, runs 0x14033DA50(game, unit, arg3, arg4, &first, &second); on success remembers the player
data's +0x381 flag and runs 0x14033EB10(game, unit, first, second, arg5, arg6 byte); on success, if the
flag was set, calls 0x14033B9A0(unit, playerData); any failure clears +0x381. Returns the result.

candidate.cpp (single exit so the result stays in esi) has the same code, registers and blocks. The only
difference is the frame: the original's stack is 16 bytes larger (sub rsp,0x58 vs 0x48), with the first
out value at rsp+0x40 instead of rsp+0x30; the second out value reuses the unit parameter's home slot in
both. Something 16 bytes sits below the first out value in the original (another local, or a bigger out
type), and I couldn't tell what from the code.
