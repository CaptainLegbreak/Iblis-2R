
## 2r-cx7a (claude), 2026-12-22 13:26:09Z

INVENTORY_UpdateWeaponGUIDOnInsert (Codex 0063D1D0), logic complete. Copying the item flags into a one-member struct before masking them gives the and eax,0x100 / jne form and the unused home slot, but ours loads the flags once (ecx) where the original loads [rcx+18h] again for 0x4000; volatile, __iso_volatile_load32, std::atomic and barriers bring the reload and also reread pItemData. Second difference: the original lays the 'set' tail out before the 'clear' one. The same flag check is what stops 0x140288930 (OnRemoval): solve both together.
