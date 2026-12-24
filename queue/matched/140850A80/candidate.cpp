#include "D2R/Allocator.h"
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Buffer_140850A80
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative when the buffer is not owned

    ~Buffer_140850A80()
    {
        if (nCapacity >= 0)
        {
            if (pData)
                reinterpret_cast<IAllocator*>(&g_0000000141C1DCD0)->Free(pData);
            pData = 0;
        }
    }
};

struct Base_140850A80
{
    char aUnknown[0x60];                    // 0x00

    ~Base_140850A80();   // 0x000000014005FB40
};

struct Object_140850A80 : Base_140850A80
{
    Buffer_140850A80 buffer;                // 0x60

    static void operator delete(void* pMemory)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pMemory)
            pAllocator->Free(pMemory);
    }
};

// Scalar deleting destructor: frees the owned buffer through the shared allocator, runs the base destructor, then
// frees the object itself when bit 0 of the flags is set.
// 0x0000000140850A80
Object_140850A80* sub_0000000140850A80(Object_140850A80* pObject, unsigned int nFlags)
{
    pObject->~Object_140850A80();
    if (nFlags & 1)
        Object_140850A80::operator delete(pObject);
    return pObject;
}
