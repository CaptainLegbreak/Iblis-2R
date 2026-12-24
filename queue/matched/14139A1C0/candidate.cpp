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
extern const char g_00000001417240F8[];   // 0x00000001417240F8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct Array_1406D70E0
{
    ~Array_1406D70E0();   // 0x00000001406D70E0
};

// The base message: its destructor leaves the base vtable.
struct Base_14139A1C0
{
    const void* pVtbl;   // 0x00

    ~Base_14139A1C0()
    {
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message.
struct Message_14139A1C0 : Base_14139A1C0
{
    ProtoString_14132B2C0 tUnknownFields;   // 0x08
    char aBuffer20[0x10];                   // 0x20
    char aPad30[0x8];
    ProtoString_14132B2C0* p38;   // 0x38
    ProtoString_14132B2C0* p40;   // 0x40
    char a48[8];   // 0x48

    ~Message_14139A1C0()
    {
        pVtbl = g_00000001417240F8;
        if (p38 != g_0000000141CFBD30)
            delete p38;
        if (p40 != g_0000000141CFBD30)
            delete p40;
        ((Array_1406D70E0*)a48)->~Array_1406D70E0();
    }
};

// The destructor.
// 0x000000014139A1C0
void sub_000000014139A1C0(Message_14139A1C0* pMessage)
{
    pMessage->~Message_14139A1C0();
}
