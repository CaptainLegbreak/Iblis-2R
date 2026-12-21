
## 2r-8hy5 (claude), 2026-12-21 02:07:02Z

# 1410C4A80
Expands a grey-plus-alpha image (2 bytes a pixel) into a new ref-counted block of 4 bytes a pixel
(grey into R, G and B, alpha kept). Block layout and allocation are the same as matched 1410C0580
(hook g_141DE7268 or 1407E2F70, vtable g_141756F50, payload aligned 16), but with no zero-size check.
Everything after the size calculation is equal. Remaining: the original keeps the pixel count
(w * (h * d)) in r9 and makes the byte size with `lea edi,[r9*4]`; ours folds it into edi with shl,
which also drops the loop alignment nop (214 vs 229 bytes). Tried an inline helper taking the pixel
count as its fourth argument and a counted loop (worse).
