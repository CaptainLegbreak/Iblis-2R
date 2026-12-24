#include "D2R/Allocator.h"
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Buffer_1408582C0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative when the buffer is not owned

    ~Buffer_1408582C0()
    {
        if (nCapacity >= 0)
        {
            if (pData)
                reinterpret_cast<IAllocator*>(&g_0000000141C1DCD0)->Free(pData);
            pData = 0;
        }
    }
};

struct Object_1408582C0
{
    char aUnknown[0x48];                    // 0x00
    Buffer_1408582C0 buffer;                // 0x48

    static void operator delete(void* pMemory)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pMemory)
            pAllocator->Free(pMemory);
    }
};

// Scalar deleting destructor: frees the owned buffer through the shared allocator, then the object itself when bit 0
// of the flags is set.
// 0x00000001408582C0
Object_1408582C0* sub_00000001408582C0(Object_1408582C0* pObject, unsigned int nFlags)
{
    pObject->~Object_1408582C0();
    if (nFlags & 1)
        Object_1408582C0::operator delete(pObject);
    return pObject;
}
