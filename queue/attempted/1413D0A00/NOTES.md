
## 2r-8hy5 (claude), 2026-12-21 05:11:52Z

# 1413D0A00 — lite serializer: repeated bytes 1, uint32 2, string 3, uint32 4, unknown fields

Body is instruction-for-instruction right (219 vs 195 only from the frame). The original
pushes rbx, rsi and rdi; ours saves rbx/rsi in home slots and pushes rdi, plus loop-align
padding. Push-style prologue family (likely PGO/size-tuned); same as 1413C22A0.
