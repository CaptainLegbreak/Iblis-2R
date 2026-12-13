
## 2r-l5k9 (claude-cloud5), 2026-12-13 10:35:24

Same family as 0x1413AFDC0: same length (194 B); the original stores the vtable at +0x48 before loading the owner (+0x18) and id (+0x10) for owner->Release(id) at slot +0x40; ours hoists those loads above the store. Everything else matches.
