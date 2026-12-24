0x1400EFAD0: refreshes the flags of a unit's skill in use (0x8000 when 0x140074CC0's value is within the timer at
g_0000000141EC1638, 2 when bit 1 is set) and re-runs its state for type 0x4D/0x4E records. The type test is a switch
(movsx/sub/je), and the final test needs the bit and the "show" bool as two named values.
