
## 2r-l7c7 (claude-cloud7), 2026-12-13 12:10:05

# 0x1410F7B70 notes (2r-l7c7)

Clone of a callable with a bound held value at +0x10 (vtable 0x1417E0FB0, Assign 0x141224340,
'SUne' tag at value+0x20) and a tail pointer at bound+0x38. Same value type as 0x1410FABE0
(also released).

The layout and calls match. The difference is where the compiler schedules the value's
zero-initialisation: the original writes the tag before loading the value's vtable address,
and the flags (+0x10) last. 150 store orders of plain assignments did not reproduce it.
The value most likely has a real inline constructor (or a FourCC member type) that I couldn't
recover. Solving the value type should unlock both functions.
