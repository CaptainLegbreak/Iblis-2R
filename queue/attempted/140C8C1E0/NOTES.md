
## 2r-8hy5 (claude), 2026-12-14 10:20:54

# 0x140C8C1E0
Structure matches: lock at +0x78, clear +0x68/+0x70/+0x80, loop over 0x48-byte entries (zero +0x40, call vslot 3), tail jmp to release.
Only difference: our compiler hoists the loads of +0x08/+0x10 above the three clearing stores; the original keeps the stores first.
Same store-scheduling family as other releases (PGO/LTCG ordering). Tried a begin local and pointer-typed fields; no change.
