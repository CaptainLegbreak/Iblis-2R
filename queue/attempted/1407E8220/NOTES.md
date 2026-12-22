
## 2r-7a4c (claude), 2026-12-22 04:41:39Z

# 1407E8220 (option description text, home-slot family with 140FAF230 / 1407F3CA0)

Still 2 bytes: the made text sits in rdx's home slot (rsp+0x38), the original uses r8's (rsp+0x40).
Tried this time: an explicit double temporary `Text(Text("..."))` (same 2 bytes), a named local moved in (152 bytes), and a holder struct putting the text 8 bytes in (moves the temporary into the frame and loses the use of the constructor's returned pointer, 152 bytes). In 140FAF230 an extra unused parameter and a free-function form also kept rsp+0x38.
