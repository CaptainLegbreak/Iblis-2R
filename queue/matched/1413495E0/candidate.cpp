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

// A heap string: its storage goes back to the engine allocator unless the capacity is negative.
struct ProtoString_14132B2C0
{
    char* pData;   // 0x00
    long long nSize;   // 0x08
    long long nCapacity;   // 0x10

    ~ProtoString_14132B2C0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }

    static void operator delete(void* pMemory)
    {
        GetAllocator()->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_000000014171A5C8[];   // 0x000000014171A5C8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

// The base message: its destructor leaves the base vtable.
struct Base_1413495E0
{
    const void* pVtbl;   // 0x00

    ~Base_1413495E0()
    {
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message.
struct Message_1413495E0 : Base_1413495E0
{
    ProtoString_14132B2C0 tUnknownFields;   // 0x08
    char aBuffer20[0x10];                   // 0x20
    char aPad30[0x10];
    ProtoString_14132B2C0* p40;   // 0x40
    char aPad48[0x8];
    ProtoString_14132B2C0* p50;   // 0x50
    char aPad58[0x8];
    char a60[8];   // 0x60
    char aPad68[0x18];
    void* p80;   // 0x80

    ~Message_1413495E0()
    {
        pVtbl = g_000000014171A5C8;
        if (p40 != g_0000000141CFBD30)
            delete p40;
        if (p50 != g_0000000141CFBD30)
            delete p50;
        ::operator delete(p80, (unsigned long long)8);
        sub_00000001406B4820((Array_1406B4820*)a60);
    }
};

// The destructor.
// 0x00000001413495E0
void sub_00000001413495E0(Message_1413495E0* pMessage)
{
    pMessage->~Message_1413495E0();
}
