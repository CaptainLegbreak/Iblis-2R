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
extern const char g_0000000141700528[];   // 0x0000000141700528
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// The base message: its destructor leaves the base vtable.
struct Base_141204E00
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_141204E00()
    {
        sub_0000000140A02FE0((void*)aMetadata);
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message.
struct Message_141204E00 : Base_141204E00
{
    char aPad18[0x8];
    char a20[8];   // 0x20
    char aPad28[0x10];
    ProtoString_14132B2C0* p38;   // 0x38
    ProtoString_14132B2C0* p40;   // 0x40
    ProtoString_14132B2C0* p48;   // 0x48

    ~Message_141204E00()
    {
        pVtbl = g_0000000141700528;
        if (p38 != g_0000000141CFBD30)
            delete p38;
        if (p40 != g_0000000141CFBD30)
            delete p40;
        if (p48 != g_0000000141CFBD30)
            delete p48;
        sub_00000001406B4820((Array_1406B4820*)a20);
    }
};

// The destructor.
// 0x0000000141204E00
void sub_0000000141204E00(Message_141204E00* pMessage)
{
    pMessage->~Message_141204E00();
}
