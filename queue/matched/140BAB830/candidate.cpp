#include "D2R/Allocator.h"
// A deleter: destroys the object in place (base vtable, then its owned buffer at +0x48 and its tagged slot at +0x18) and gives its memory
// back to the default allocator.

struct TaggedSlot14007E4D0
{
    unsigned long long nValue;
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_140BAB830
{
    void* pData;                        // 0x00
    char unk0x08[0x08];                 // 0x08
    long long nCapacity;                // 0x10
};

inline void FreeBuffer_140BAB830(Buffer_140BAB830* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pData = pBuffer->pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}

struct Object140BAB830
{
    const void* pVtbl;                  // 0x00
    char unk0x08[0x10];                 // 0x08
    TaggedSlot14007E4D0 tSlot;          // 0x18
    char unk0x20[0x28];                 // 0x20
    Buffer_140BAB830 tBuffer;           // 0x48
};

extern const char g_000000014164ABA8[];   // 0x000000014164ABA8
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0

// 0x0000000140BAB830
void sub_0000000140BAB830(void* pThis, Object140BAB830* pObject)
{
    if (pObject)
    {
        pObject->pVtbl = g_000000014164ABA8;
        FreeBuffer_140BAB830(&pObject->tBuffer);
        sub_000000014007E4D0(&pObject->tSlot);
        GetAllocator()->Free(pObject);
    }
}
