#include "D2R/Allocator.h"
struct Element_140724520
{
    virtual void Destroy(unsigned int nFlags);
};

struct Array_140724520
{
    Element_140724520** ppData;             // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
};

// Deletes every element, then frees the storage.
// 0x0000000140724520
void sub_0000000140724520(Array_140724520* pThis)
{
    for (int i = 0; i < pThis->nCount; ++i)
    {
        if (pThis->ppData[i])
            pThis->ppData[i]->Destroy(1);
    }
    void* pData = pThis->ppData;
    IAllocator* pAllocator = GetAllocator();
    if (pData)
        pAllocator->Free(pData);
}
