
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 16:12:03

# 0x1410385B0 (lane 2r-l4k9)
Calls 0x141035220 with identity row abs(mode.nValue)-1 of g_142091C90, size (axis+4)*16 and scale = sign of nValue.
The original copies 8 bytes of the mode row to a stack local (movsd) and reloads the int, then builds the sign with
sar/and -2/inc and no saved register. A whole-row copy (best.cpp, ax8) reproduces the movsd copy but the sign becomes
cmovs with ebx=-1 (push rbx, 132 vs 125). Copying only the int scalarises the copy (115).
Tried: separate sign local, float local, inline helpers, 8-byte {int,int} and {int,float} sub-struct copies.
Sibling 141035350 (attempted) and matched 141005A00/1410059A0 use the same table.
