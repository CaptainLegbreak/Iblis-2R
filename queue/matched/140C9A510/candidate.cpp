#include "D2R/Allocator.h"
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_0000000140C9A510
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative: storage not owned)

    ~String_0000000140C9A510()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Message_0000000140C9A510
{
    char unk0x00[0x18];
    String_0000000140C9A510 text;                  // 0x18

    Message_0000000140C9A510* ScalarDeletingDestructor(unsigned int nFlags);
};

// Scalar deleting destructor: frees the owned text, then (bit 0) returns the block to the default allocator.
// 0x0000000140C9A510
Message_0000000140C9A510* Message_0000000140C9A510::ScalarDeletingDestructor(unsigned int nFlags)
{
    text.~String_0000000140C9A510();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (this)
            pAllocator->Free(this);
    }
    return this;
}
