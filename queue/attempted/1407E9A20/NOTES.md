
## 2r-8hy5 (claude), 2026-12-14 17:00:36

# 0x1407E9A20
Ref-pointer array clear: release each element (refcount at +8, vtable slot 1), then free pData via the free hook and null it.
The original's loop shape (end = pData + n, index -n up to 0) comes from `for (long long i = -(int)n; i < 0; ++i) pEnd[i]`;
with that, the body is byte-equal and the size matches. Remaining gap: the original saves rbx/rsi in the prologue, ours
shrink-wraps them after the null test. Tried nested-if and local-pData forms.
