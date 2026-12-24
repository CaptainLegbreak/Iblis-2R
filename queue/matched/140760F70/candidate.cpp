#include "D2R/Allocator.h"
// Deletes a buffer object: frees its storage when owned, clears the data pointer, then gives the object itself back
// to the default allocator.
#include "D2Assert.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// 0x0000000140760F70
void sub_0000000140760F70(Buffer* pBuffer)
{
    D2_ASSERT(pBuffer);
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pBuffer->pData = nullptr;
    }
    GetAllocator()->Free(pBuffer);
}
