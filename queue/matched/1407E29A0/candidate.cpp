#include "D2R/Allocator.h"
struct Buffer_1407E29A0
{
    void* p0;                               // 0x00
    void* pData;                            // 0x08
};

// 0x00000001407E29A0
Buffer_1407E29A0* sub_00000001407E29A0(Buffer_1407E29A0* pBuffer)
{
    void* pData = pBuffer->pData;
    IAllocator* pAllocator = GetAllocator();
    if (pData)
        pAllocator->Free(pData);
    GetAllocator()->Free(pBuffer);
    return pBuffer;
}
