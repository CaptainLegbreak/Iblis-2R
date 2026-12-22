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
extern void* g_0000000141802038[];   // 0x0000000141802038
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

// The base message: its destructor leaves the base vtable.
struct Base_141416ED0
{
    const void* pVtbl;   // 0x00

    ~Base_141416ED0()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message.
struct Message_141416ED0 : Base_141416ED0
{
    ProtoString_1413B9650 tUnknownFields;   // 0x08
    char aBuffer20[0x10];                   // 0x20
    char aPad30[0x8];
    ProtoString_1413B9650* p38;   // 0x38
    char a40[8];   // 0x40
    char aPad48[0x10];
    char a58[8];   // 0x58
    char aPad60[0x10];
    ProtoString_1413B9650* p70;   // 0x70

    ~Message_141416ED0()
    {
        pVtbl = g_0000000141802038;
        if (p38 != g_0000000141DEAF58)
            delete p38;
        if (p70 != g_0000000141DEAF58)
            delete p70;
        sub_0000000140724520((Array_140724520*)a58);
        sub_0000000140724520((Array_140724520*)a40);
    }
};

// The destructor.
// 0x0000000141416ED0
void sub_0000000141416ED0(Message_141416ED0* pMessage)
{
    pMessage->~Message_141416ED0();
}
