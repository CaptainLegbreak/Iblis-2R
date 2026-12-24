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

struct ProtoString_14132B2C0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~ProtoString_14132B2C0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

// Destroys the global string and frees it through the default allocator.
// 0x00000001409EF4D0
void sub_00000001409EF4D0()
{
    ProtoString_14132B2C0* p = g_0000000141CFBD30;
    if (p)
    {
        p->~ProtoString_14132B2C0();
        GetAllocator()->Free(p);
    }
}
