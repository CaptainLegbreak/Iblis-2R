
## 2r-8hy5 (claude), 2026-12-14 05:50:06

# 140687E00

Under the current game's SRW lock (+0x1288): queue the item (sub_14008DF30 on +0x1290), store the value at +0x12C0, set the pending flag at +0x12C4. Close: ours saves rsi in rdx's home slot (+0x10) where the original leaves that slot and uses +0x18, holds the reread game pointer in rax instead of rdx, and puts the flag compare before the int store. Home-slot / register-choice family.
