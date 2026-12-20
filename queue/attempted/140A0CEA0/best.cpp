#include <string.h>

// An allocator given as a table of callbacks, each taking the table itself.
struct Alloc_140A0CEA0
{
    void* pUser;                                                                            // 0x00
    void* (*pfnAlloc)(Alloc_140A0CEA0* pAlloc, int nBytes);                                 // 0x08
    void (*pfnFree)(Alloc_140A0CEA0* pAlloc, void* pMemory);                                // 0x10
    void* (*pfnRealloc)(Alloc_140A0CEA0* pAlloc, int nOldBytes, int nNewBytes, void* pMemory); // 0x18
};

// Grows an array of nCount elements of nSize bytes to at least nNewCount, zeroing the new part:
// 0 on success, 6 when the size overflows, 0x40 when memory runs out.
// 0x0000000140A0CEA0
int sub_0000000140A0CEA0(Alloc_140A0CEA0* pAlloc, unsigned int* pCount, unsigned int nSize, void** ppData, unsigned int nNewCount)
{
    if (*pCount >= nNewCount)
        return 0;
    void* pOld = *ppData;
    int nOldBytes = *pCount * nSize;
    int nNewBytes = nSize * nNewCount;
    if (nOldBytes < 0 || nNewBytes < 0)
    {
        *ppData = pOld;
        return 6;
    }
    void* pNew;
    if (nNewBytes == 0)
    {
        if (pOld)
            pAlloc->pfnFree(pAlloc, pOld);
        pNew = 0;
    }
    else
    {
        if (nOldBytes == 0)
        {
            pNew = pAlloc->pfnAlloc(pAlloc, nNewBytes);
            if (!pNew)
            {
                *ppData = pNew;
                return 0x40;
            }
        }
        else
        {
            pNew = pAlloc->pfnRealloc(pAlloc, nOldBytes, nNewBytes, pOld);
            if (!pNew)
            {
                *ppData = pOld;
                return 0x40;
            }
        }
        if (nNewBytes > nOldBytes)
            memset((char*)pNew + nOldBytes, 0, nNewBytes - nOldBytes);
    }
    *ppData = pNew;
    *pCount = nNewCount;
    return 0;
}
