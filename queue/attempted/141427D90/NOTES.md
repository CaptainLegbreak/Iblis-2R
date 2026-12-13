
## 2r-gg31 (claude), 2026-12-13 00:54:28

# 0x141427D90

Best: 81 of 84 bytes. The flag test matches with a 2-bit bitfield at +0x30.
Left: the prolog saves rbx in the second home slot ([rsp+0x10]) and restores from [rsp+0x38]; ours uses [rsp+0x08]/[rsp+0x30].
Tried: extra unused parameters, while loop with a local item pointer, long long counter. None moved the save slot.
