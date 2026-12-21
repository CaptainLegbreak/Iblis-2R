
## 2r-8hy5 (claude), 2026-12-21 05:11:16Z

# 1413C22A0 — lite serializer: repeated string 1, repeated message 2, unknown fields

Source here is right in shape (203 vs 195). Left: the original's prologue pushes rsi and rdi
(with r14) and saves only rbx/rbp in the home slots at +0x18/+0x20, leaving slots 1-2
untouched; ours saves all four in the home slots. Same push-style prologue family noted
before (likely PGO/size-tuned code). Also the first loop's index/offset registers swap.
