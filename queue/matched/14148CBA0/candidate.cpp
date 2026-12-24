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
extern const char g_0000000141734060[];   // 0x0000000141734060
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

// The base message: its destructor leaves the base vtable.
struct Base_14148CBA0
{
    const void* pVtbl;   // 0x00

    ~Base_14148CBA0()
    {
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message.
struct Message_14148CBA0 : Base_14148CBA0
{
    ProtoString_14132B2C0 tUnknownFields;   // 0x08
    char aBuffer20[0x10];                   // 0x20
    char aPad30[0x8];
    ProtoString_14132B2C0* p38;   // 0x38
    char aPad40[0x18];
    char a58[8];   // 0x58

    ~Message_14148CBA0()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the first string check
        if (p38 != g_0000000141CFBD30)
        {
            pVtbl = g_0000000141734060;
            delete p38;
        }
        else
            pVtbl = g_0000000141734060;
        sub_00000001406B4820((Array_1406B4820*)a58);
    }
};

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x000000014148CBA0
Message_14148CBA0* sub_000000014148CBA0(Message_14148CBA0* pMessage, unsigned int nFlags)
{
    pMessage->~Message_14148CBA0();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pMessage);
    }
    return pMessage;
}
