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

// A heap string: its storage goes back to the engine allocator unless the capacity is negative.
struct ProtoString_1413B9650
{
    char* pData;   // 0x00
    long long nSize;   // 0x08
    long long nCapacity;   // 0x10

    ~ProtoString_1413B9650()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }

    static void operator delete(void* pMemory)
    {
        GetAllocator()->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

// A generated message with 8 string fields.
struct Message_1415241B0
{
    char aPad00[0x38];   // 0x00
    ProtoString_1413B9650* pString38;   // 0x38
    ProtoString_1413B9650* pString40;   // 0x40
    ProtoString_1413B9650* pString48;   // 0x48
    ProtoString_1413B9650* pString50;   // 0x50
    char aPad58[0x8];   // 0x58
    ProtoString_1413B9650* pString60;   // 0x60
    char aPad68[0x98 - 0x68];   // 0x68
    ProtoString_1413B9650* pString98;   // 0x98
    char aPadA0[0xF0 - 0xA0];   // 0xA0
    ProtoString_1413B9650* pStringF0;   // 0xF0
    ProtoString_1413B9650* pStringF8;   // 0xF8

    void sub_00000001415241B0();
};

// Frees the strings of its own that the message holds.
// 0x00000001415241B0
void Message_1415241B0::sub_00000001415241B0()
{
    if (pString38 != g_0000000141DEAF58)
        delete pString38;
    if (pString40 != g_0000000141DEAF58)
        delete pString40;
    if (pString48 != g_0000000141DEAF58)
        delete pString48;
    if (pString50 != g_0000000141DEAF58)
        delete pString50;
    if (pString60 != g_0000000141DEAF58)
        delete pString60;
    if (pString98 != g_0000000141DEAF58)
        delete pString98;
    if (pStringF0 != g_0000000141DEAF58)
        delete pStringF0;
    if (pStringF8 != g_0000000141DEAF58)
        delete pStringF8;
}
