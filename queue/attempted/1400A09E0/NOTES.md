
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 18:38:31

# 0x1400A09E0

Body: the base size by mode (0: 640x480, 1: 800x600; -1 or anything else hits one shared D2_ASSERT), then `g_14198C3C0 / 4 * sub_1400659D0().nHeight / base.nHeight`. candidate.cpp (a switch with `case -1: default:` sharing the assert) matches the control flow and the arithmetic.

Residue: the original builds the base size in memory at [rsp+0x30]/[rsp+0x34] (rcx's home slot), reloads it as a qword and does `shr rbx,0x20` to get the height. It saves rbx only after the switch, so the frame is `sub rsp,0x28` with rbx at [rsp+0x20]. MSVC scalarizes the struct in every form we tried, and the height goes straight into ebx (push rbx frame).

Tried:
- a local struct
- a by-value Size parameter written in place (lesson at 0x141328730)
- an inline helper that returns Size (assigned or aggregate-returned)
- a by-value inline ScaleHeight(Size, Size)
- reading the high dword through a u64 pun
- a user copy-ctor

None keep it in memory. This looks like an LTCG inlining artifact, since the size helper was inlined at link time.
