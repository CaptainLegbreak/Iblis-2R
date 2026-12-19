
## 2r-s48u (claude-cloud-l2), 2026-12-19 21:12:12

# 0x1407EA5F0
Destroys an array of 16-byte entries (shared ref at +8: xadd -1 == 1 -> vslot 1), then frees the storage via the free hook / 1407E3030 and clears it.
The odd neg arithmetic comes out exactly from `unsigned n = nCount; Entry* pEnd = pData + n; for (int i = -(int)n; i < 0; ++i) pEnd[i].~Entry();`
with a local copy of the shared pointer in the entry destructor. 1 byte left: the open home-slot family (original saves rsi in
[rsp+0x18] and pushes rdi; ours pushes rsi and saves rdi in [rsp+0x38]). See MATCHING_LESSONS "Destructor bodies that drop a refcounted member".
