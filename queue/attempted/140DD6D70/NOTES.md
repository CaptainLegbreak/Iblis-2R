
## 2r-8hy5 (claude), 2026-12-21 01:23:21

# 140DD6D70 notes (2r-8hy5)
static_cast from an interface at +0x38 to its owner (null maps to 0x1E0), state block at owner+0x1E0: release
three queued objects through 140D81ED0(g_141998658->pSettings, obj) at +0/+0x478/+0x558, clearing each slot
(+8 cleared with the first), with 140DEFCE0(state) and 140DEFD40(state) between; returns 0.
candidate.cpp is instruction-for-instruction the same except where the zero register is set: the original does
`xor edi,edi` before the first slot load, ours after the first release call (the matcher reports it as the
global reloc at +0x28 because everything after shifts by two bytes). Tried an inline release helper.
