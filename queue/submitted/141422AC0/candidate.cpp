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
extern void* g_0000000141810830[];   // 0x0000000141810830
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

// The base message: its destructor leaves the base vtable.
struct Base_141422AC0
{
    const void* pVtbl;   // 0x00

    ~Base_141422AC0()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message.
struct Message_141422AC0 : Base_141422AC0
{
    ProtoString_1413B9650 tUnknownFields;   // 0x08
    char aBuffer20[0x10];                   // 0x20
    char aPad30[0x10];
    ProtoString_1413B9650* p40;   // 0x40
    ProtoString_1413B9650* p48;   // 0x48
    char a50[8];   // 0x50
    char aPad58[0x10];
    char a68[8];   // 0x68

    ~Message_141422AC0()
    {
        pVtbl = g_0000000141810830;
        if (p40 != g_0000000141DEAF58)
            delete p40;
        if (p48 != g_0000000141DEAF58)
            delete p48;
        sub_0000000140724520((Array_140724520*)a68);
        sub_0000000140724520((Array_140724520*)a50);
    }
};

// The destructor.
// 0x0000000141422AC0
void sub_0000000141422AC0(Message_141422AC0* pMessage)
{
    pMessage->~Message_141422AC0();
}
