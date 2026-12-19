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

struct ProtoString_1413B9650
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~ProtoString_1413B9650()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

// Destroys the global string and frees it through the default allocator.
// 0x0000000140A691E0
void sub_0000000140A691E0()
{
    ProtoString_1413B9650* p = g_0000000141DEAF58;
    if (p)
    {
        p->~ProtoString_1413B9650();
        GetAllocator()->Free(p);
    }
}
