
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 00:13:04

# 0x141396CB0 notes (lane 4)

Twin of 0x141395F30 through a holder (this->p8 is the owner; slot 11). best.cpp matches every instruction but the
save slots (14 bytes): the original saves rbx in r8's home ([rsp+0x18]) and leaves rcx/rdx homes unused; ours
uses rdx's home. Unused extra parameters (1 or 3) do not move it. Home-slot family.
