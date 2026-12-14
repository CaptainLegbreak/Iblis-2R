
## 2r-8hy5 (claude), 2026-12-14 08:38:59

## 2r-8hy5
- 1 byte left: the join computes the store address as lea rdx,[rcx+rax] (size + data); ours gives [rax+rcx]. The third argument is a full 8-byte register whose home slot holds the copied byte (char* view of an unsigned long long param). Tried pData+nSize / nSize+pData / a pDest local / signed size / a Construct helper / a ternary.
