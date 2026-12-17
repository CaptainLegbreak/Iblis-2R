typedef unsigned long long size_t;
typedef void* (*ReallocFn)(void*, size_t, int);
extern ReallocFn volatile g_0000000141996908; // 0x0000000141996908
void sub_00000001407E2F40(void*, void*, void*, int, int); // 0x00000001407E2F40
// iblis: differs alignment is truncated to the observed 32-bit allocator interface.
// 0x00000001407E2E00
void* sub_00000001407E2E00(void* pMemory, size_t nSize, unsigned int nAlign, int nFlags)
{
    size_t nOldSize = 0;
    void* pBase = nullptr;
    if (pMemory) {
        pBase = ((void**)pMemory)[-1];
        nOldSize = ((size_t*)pMemory)[-2];
    }
    unsigned int nExtra = (unsigned int)nAlign + 15;
    size_t nTotal = nSize + nExtra;
    void* pNewBase = g_0000000141996908(pBase, nTotal, nFlags);
    if (!pNewBase) {
        bool bRetry = false;
        sub_00000001407E2F40(&bRetry, (void*)nTotal, (void*)nTotal, (int)nAlign, nFlags);
        if (!bRetry) return nullptr;
        pNewBase = g_0000000141996908(pBase, nTotal, nFlags);
        if (!pNewBase) return nullptr;
    }
    unsigned char* pNew = (unsigned char*)(((size_t)pNewBase + nExtra) & -(size_t)(unsigned int)nAlign);
    int nOldOffset = (int)((size_t)pMemory - (size_t)pBase);
    int nNewOffset = (int)((size_t)pNew - (size_t)pNewBase);
    if (nOldOffset != nNewOffset) {
        int nDifference = nOldOffset - nNewOffset;
        size_t nCopy = nSize < nOldSize ? nSize : nOldSize;
        if (nDifference < 0) {
            unsigned char* pDest = pNew + nCopy;
            unsigned char* pSource = pDest + nDifference;
            while (nCopy--) *--pDest = *--pSource;
        } else {
            unsigned char* pDest = pNew;
            while (nCopy--) { *pDest = pDest[nDifference]; ++pDest; }
        }
    }
    ((size_t*)pNew)[-2] = nSize;
    ((void**)pNew)[-1] = pNewBase;
    return pNew;
}

