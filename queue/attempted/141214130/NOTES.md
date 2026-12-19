
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 23:47:16

# 0x141214130 notes (lane 4)

Same family as 0x140D71CB0 (see its NOTES.md): protobuf message-field serializer whose body matches but whose
save layout (0x30 frame, rsi/rbp in the frame, rbx in r8's home) differs by 9 bytes. 43 functions in the image share
this exact prologue. The out-of-line fast path and the layout look PGO-made; no source change moved the saves.
