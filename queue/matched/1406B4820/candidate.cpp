#include "D2R/Allocator.h"
struct Element_1406B4820
{
    virtual void Destroy(unsigned int nFlags);
};

struct Array_1406B4820
{
    Element_1406B4820** ppData;             // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
};

// Deletes every element, then frees the storage.
// 0x00000001406B4820
void sub_00000001406B4820(Array_1406B4820* pThis)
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
