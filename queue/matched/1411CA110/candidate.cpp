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

// A generated message with 10 string fields.
struct Message_1411CA110
{
    char aPad00[0x18];   // 0x00
    ProtoString_1413B9650* pString18;   // 0x18
    ProtoString_1413B9650* pString20;   // 0x20
    ProtoString_1413B9650* pString28;   // 0x28
    ProtoString_1413B9650* pString30;   // 0x30
    ProtoString_1413B9650* pString38;   // 0x38
    char aPad40[0x8];   // 0x40
    ProtoString_1413B9650* pString48;   // 0x48
    ProtoString_1413B9650* pString50;   // 0x50
    ProtoString_1413B9650* pString58;   // 0x58
    ProtoString_1413B9650* pString60;   // 0x60
    ProtoString_1413B9650* pString68;   // 0x68

    void SharedDtor();
};

// Frees the strings of its own that the message holds.
// 0x00000001411CA110
void Message_1411CA110::SharedDtor()
{
    if (pString18 != g_0000000141DEAF58)
        delete pString18;
    if (pString20 != g_0000000141DEAF58)
        delete pString20;
    if (pString28 != g_0000000141DEAF58)
        delete pString28;
    if (pString30 != g_0000000141DEAF58)
        delete pString30;
    if (pString38 != g_0000000141DEAF58)
        delete pString38;
    if (pString48 != g_0000000141DEAF58)
        delete pString48;
    if (pString50 != g_0000000141DEAF58)
        delete pString50;
    if (pString58 != g_0000000141DEAF58)
        delete pString58;
    if (pString60 != g_0000000141DEAF58)
        delete pString60;
    if (pString68 != g_0000000141DEAF58)
        delete pString68;
}
