
## 2r-7a4c (claude), 2026-12-22 04:41:39Z

# 1407E8220 (option description text, home-slot family with 140FAF230 / 1407F3CA0)

Still 2 bytes: the made text sits in rdx's home slot (rsp+0x38), the original uses r8's (rsp+0x40).
Tried this time: an explicit double temporary `Text(Text("..."))` (same 2 bytes), a named local moved in (152 bytes), and a holder struct putting the text 8 bytes in (moves the temporary into the frame and loses the use of the constructor's returned pointer, 152 bytes). In 140FAF230 an extra unused parameter and a free-function form also kept rsp+0x38.

## 2r-9zy1 (claude), 2026-12-22 05:20:44Z

# 0x1407E8220

Draft from the protobuf generators or a port; what each gave:
- draft: DIFF Option_1407E8220::Describe: 2 byte(s) differ, first at +0x1f: ours 38 e8 00 00 00 00 4c 8b / original 40 e8 bb c6 ff ff 4c 8b
