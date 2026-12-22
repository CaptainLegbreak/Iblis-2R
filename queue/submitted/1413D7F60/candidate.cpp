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
extern void* g_0000000141806FF0[];   // 0x0000000141806FF0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

// The base message: its destructor leaves the base vtable.
struct Base_1413D7F60
{
    const void* pVtbl;   // 0x00

    ~Base_1413D7F60()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message.
struct Message_1413D7F60 : Base_1413D7F60
{
    ProtoString_1413B9650 tUnknownFields;   // 0x08
    char aBuffer20[0x10];                   // 0x20
    char aPad30[0x10];
    ProtoString_1413B9650* p40;   // 0x40
    char aPad48[0x8];
    ProtoString_1413B9650* p50;   // 0x50
    char aPad58[0x8];
    char a60[8];   // 0x60
    char aPad68[0x18];
    void* p80;   // 0x80

    ~Message_1413D7F60()
    {
        pVtbl = g_0000000141806FF0;
        if (p40 != g_0000000141DEAF58)
            delete p40;
        if (p50 != g_0000000141DEAF58)
            delete p50;
        ::operator delete(p80, (unsigned long long)8);
        sub_0000000140724520((Array_140724520*)a60);
    }
};

// The destructor.
// 0x00000001413D7F60
void sub_00000001413D7F60(Message_1413D7F60* pMessage)
{
    pMessage->~Message_1413D7F60();
}
