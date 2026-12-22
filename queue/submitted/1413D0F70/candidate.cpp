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
extern const char g_0000000141806560[];   // 0x0000000141806560
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct SubMessage_1413D0F70
{
    virtual void* Delete(unsigned int nFlags);
};
struct Message_1413D0F70;
extern Message_1413D0F70* default_instance_;   // 0x0000000141E106E0

// A message with two string fields (+0x38, +0x40), one sub-message (+0x48) and its unknown fields kept as a string
// at +0x08 (a lite message).
struct Message_1413D0F70
{
    const void* pVtbl;   // 0x00
    char* pUnknownData;   // 0x08
    long long nUnknownSize;   // 0x10
    long long nUnknownCapacity;   // 0x18
    char aPad20[0x18];
    ProtoString_1413B9650* p38;   // 0x38
    ProtoString_1413B9650* p40;   // 0x40
    SubMessage_1413D0F70* p48;   // 0x48

    ~Message_1413D0F70();
};

// 0x00000001413D0F70
Message_1413D0F70::~Message_1413D0F70()
{
    pVtbl = g_0000000141806560;
    if (p38 != g_0000000141DEAF58 && p38)
        delete p38;
    if (p40 != g_0000000141DEAF58 && p40)
        delete p40;
    if (this != default_instance_)
    {
        if (p48)
            p48->Delete(1);
    }
    if (nUnknownCapacity >= 0)
    {
        void* pMemory = pUnknownData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    pVtbl = g_000000014176C5F0;
}
