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
extern const char g_000000014171F8E8[];   // 0x000000014171F8E8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// The base message: its destructor leaves the base vtable.
struct Base_1413871B0
{
    const void* pVtbl;   // 0x00

    ~Base_1413871B0()
    {
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message with 1 string field(s).
struct Message_1413871B0 : Base_1413871B0
{
    ProtoString_14132B2C0 tUnknownFields;   // 0x08
    char aBuffer20[0x10];                   // 0x20
    char aPad30[0x8];
    ProtoString_14132B2C0* pString38;   // 0x38

    // Deletes each string that is not the shared empty one.
    ~Message_1413871B0()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the first string check
        if (pString38 != g_0000000141CFBD30)
        {
            pVtbl = g_000000014171F8E8;
            delete pString38;
        }
        else
            pVtbl = g_000000014171F8E8;
    }
};

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x00000001413871B0
Message_1413871B0* sub_00000001413871B0(Message_1413871B0* pMessage, unsigned int nFlags)
{
    pMessage->~Message_1413871B0();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pMessage);
    }
    return pMessage;
}
