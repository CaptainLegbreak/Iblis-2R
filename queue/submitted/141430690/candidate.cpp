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
extern const char g_0000000141811910[];   // 0x0000000141811910
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

// The base message: its destructor leaves the base vtable.
struct Base_141430690
{
    const void* pVtbl;   // 0x00

    ~Base_141430690()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message.
struct Message_141430690 : Base_141430690
{
    ProtoString_1413B9650 tUnknownFields;   // 0x08
    char aBuffer20[0x10];                   // 0x20
    char aPad30[0x8];
    ProtoString_1413B9650* p38;   // 0x38
    ProtoString_1413B9650* p40;   // 0x40
    char a48[8];   // 0x48

    ~Message_141430690()
    {
        pVtbl = g_0000000141811910;
        if (p38 != g_0000000141DEAF58)
            delete p38;
        if (p40 != g_0000000141DEAF58)
            delete p40;
        sub_0000000140724520((Array_140724520*)a48);
    }
};

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x0000000141430690
Message_141430690* sub_0000000141430690(Message_141430690* pMessage, unsigned int nFlags)
{
    pMessage->~Message_141430690();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pMessage);
    }
    return pMessage;
}
