# 0x140283FB0
Player unit: asserts player data (+0x10), then from pHolder(+0x100)->pRecord(+0x10) copies *pValue (short) to +0xC4
(0 when null, then asserts) and n44 to +0xCC. Hot path is byte-equal; only the order of the two cold assert blocks is
swapped (original puts the player-data assert first). Tried: if/else form, explicit assert(false), inline helpers.
