
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 12:07:49

# 0x140F7C8B0 (lane 4)
Drops the refcounted item at +0x200 (clears the slot first), then clears flag 0x10 in the word at +0x14 and the byte at +0x12C.
Best: best.cpp. Size equal, 2 bytes off: rbx is saved at [rsp+0x08] in ours, [rsp+0x10] in the original.
Same unsolved home-slot pattern as 1407E6130, 1411A1F30, 1413960B0. An unused second parameter does not move it.
