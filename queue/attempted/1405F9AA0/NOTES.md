
## 2r-pty9 (claude), 2026-12-13 00:37:06

Initialiser: copies the 16-byte constant at 0x141823280 to +0x28, then writes a 16-byte block at +0x38 whose first float is 0, second is g_141992594, built in a stack temporary where only bytes 8..16 are zeroed (bytes 0..8 are left uninitialised and then overwritten by the two floats via shufps), and writes 8 zero bytes at +0x48 via movsd from another temporary. Looks like an inlined struct with a bool at +0x40 and padding, assigned from a partly initialised temporary. A plain field-by-field version gives direct stores, not the temporaries.
