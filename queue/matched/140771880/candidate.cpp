#include "D2R/Allocator.h"
struct Buffer_140771880
{
    void* p0;                               // 0x00
    void* pData;                            // 0x08
};

// 0x0000000140771880
Buffer_140771880* sub_0000000140771880(Buffer_140771880* pBuffer)
{
    void* pData = pBuffer->pData;
    IAllocator* pAllocator = GetAllocator();
    if (pData)
        pAllocator->Free(pData);
    GetAllocator()->Free(pBuffer);
    return pBuffer;
}
