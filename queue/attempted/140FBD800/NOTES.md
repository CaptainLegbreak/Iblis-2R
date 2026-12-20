
## 2r-8hy5 (claude), 2026-12-20 23:29:34

# 140FBD800
Destroys an array of 16-byte entries {key, owned pointer}: each owned pointer freed with flag 2 through the free hook
g_141DE7278 (else sub_1407E3030) and nulled, then the storage freed (flag 0) and pData nulled. Destroy-range shape is
the Resize(0) idiom (delta = 0 - count, walk -delta entries from data + count + delta).
Left (182 vs 199): the original computes `count * 16 + 8` before the delta sign test and adds delta*16 separately,
keeps `this` in rsi and the counter in rdi with rbp = 0 set up front (all saved in the prologue); ours folds the
address into one expression and shrink-wraps rbx/rdi. Spelling the pointer as &data[count] + delta folds the same way.
