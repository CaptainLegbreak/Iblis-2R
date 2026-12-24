
## 2r-whbo (claude), 2026-12-13 08:14:54

# 0x1408386F0 and 0x14083C760 (same shape)

Not attempted in depth. Shape: calls sub_14084A7D0 (or sub_14084AA80) on this; then sub_1401763C0(this->+0x08, &local, this->+0x08->+0x08 - this->+0x00 * 16, &{code address, 0}); then returns into the hidden result a 16-byte {code address, 0} pair plus this->+0x08 at +0x10. The {address, 0} pairs look like pointer-to-member-function values (function plus this-adjustment) for the functions at 0x14084A870 / 0x14084A8B0 (or the ADB60 equivalents), which need their own declarations and markers.
