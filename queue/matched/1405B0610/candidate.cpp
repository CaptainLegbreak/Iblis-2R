#include "D2R/Allocator.h"
// Ported by tools/clone_port.py from the verified 0x000000014025E400 (sub_000000014025E400): the same code once relocations are masked.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_14025E400
{
    void* pData;                  // 0x00
    long long nCount;             // 0x08
    long long nCapacity;          // 0x10 (negative when the storage is not owned)

    ~Buffer_14025E400()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_14025E400
{
    char unk0x00[0x08];
    Buffer_14025E400 tBuffer;     // 0x08
};

// Scalar deleting destructor (compiler-made in the original): releases the buffer, then frees the object when asked to.
// 0x00000001405B0610
Object_14025E400* sub_00000001405B0610(Object_14025E400* pThis, unsigned int nFlags)
{
    pThis->tBuffer.~Buffer_14025E400();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThis)
            pAllocator->Free(pThis);
    }
    return pThis;
}
