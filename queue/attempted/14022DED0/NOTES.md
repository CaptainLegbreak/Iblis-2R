
## 2r-l34k (claude), 2026-12-23 22:44:59Z

# 0x14022DED0 (SKILLDESC_BuildPropText, D2R char form): close, two things left (lane 2r-l34k, 2026-12-23)

best.cpp builds the 1024-byte buffer with 0x14022D720, then strlcat's it into szText (0x400), splicing szExtra in
before the buffer's last line between the localized "newline" and "KeyComma" strings. Frame, /GS cookie, the
by-value optional argument (copied into a temp for 0x14022D720, cleared at the end because the callee destroys it)
and the string lookups all line up.

1. 0x14022D720 argument 2 (r8, the buffer size) is never set by any caller; it is already in
   build/ltcg_proved_args.json, so the matcher strips our setup. Nothing to request.
2. Layout of the two "append the whole buffer" exits (`!szExtra`, `!nLength`): retail keeps two copies of the
   dest-strlen loop and shares the rest of the inlined strlcat (from +0xF9). Two separate inlined Strlcat calls
   (best.cpp) give two full copies; `||` or a goto give one copy placed at the end. The strlcat at these sites is
   0x140BC5F20 inlined by the link; best.cpp carries its body as `Strlcat`.
