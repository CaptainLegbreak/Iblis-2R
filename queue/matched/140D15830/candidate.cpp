#include "D2R/Allocator.h"
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_0000000140D15830
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative: storage not owned)

    ~String_0000000140D15830()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Message_0000000140D15830
{
    char unk0x00[0x10];
    String_0000000140D15830 text;                  // 0x10

    Message_0000000140D15830* ScalarDeletingDestructor(unsigned int nFlags);
};

// Scalar deleting destructor: frees the owned text, then (bit 0) returns the block to the default allocator.
// 0x0000000140D15830
Message_0000000140D15830* Message_0000000140D15830::ScalarDeletingDestructor(unsigned int nFlags)
{
    text.~String_0000000140D15830();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (this)
            pAllocator->Free(this);
    }
    return this;
}
