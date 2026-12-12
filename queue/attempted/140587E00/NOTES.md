
## 2r-uct3 (claude), 2026-12-12 23:48:34

Shape: build a two-int key from two calls to the same getter (stored at [rsp+0x30], [rsp+0x34]), set a binding {key high half read back via a qword load and shr 32, handler address}, then call sub_00000001406E84E0(&g_0000000141E29410, &key, &binding).
Body is byte-identical except the frame: the original reserves 0x58 with the key at rsp+0x30, here the frame is 0x38 and the key goes into the home area at rsp+0x40. Making the key or binding larger to push the frame up turns on the /GS cookie (102 bytes). The original likely had another temporary that the optimizer removed after frame layout.
