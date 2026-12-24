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

// A generated submessage, destroyed through its scalar deleting destructor.
struct SubMessage_141488200
{
    virtual ~SubMessage_141488200();
};

// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_00000001417339E8[];   // 0x00000001417339E8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Deletable_0000000141482FB0
{
    virtual ~Deletable_0000000141482FB0();
};
// the default instance
extern Deletable_0000000141482FB0* Context_default_instance_;   // 0x0000000141D22130

// A generated message with 2 string fields and 7 submessages.
struct Message_141488200
{
    const void* pVtbl;   // 0x00
    char* pUnknownData;   // 0x08
    long long nUnknownSize;   // 0x10
    long long nUnknownCapacity;   // 0x18
    char aPad20[0x18];   // 0x20
    SubMessage_141488200* pMessage38;   // 0x38
    char aPad40[0x10];   // 0x40
    SubMessage_141488200* pMessage50;   // 0x50
    SubMessage_141488200* pMessage58;   // 0x58
    ProtoString_14132B2C0* pString60;   // 0x60
    char aPad68[0x10];   // 0x68
    ProtoString_14132B2C0* pString78;   // 0x78
    SubMessage_141488200* pMessage80;   // 0x80
    SubMessage_141488200* pMessage88;   // 0x88
    SubMessage_141488200* pMessage90;   // 0x90
    SubMessage_141488200* pMessage98;   // 0x98

    ~Message_141488200();
};

// 0x0000000141488200
Message_141488200::~Message_141488200()
{
    pVtbl = g_00000001417339E8;
    if (pString60 != g_0000000141CFBD30)
        delete pString60;
    if (pString78 != g_0000000141CFBD30)
        delete pString78;
    if (reinterpret_cast<void*>(this) != Context_default_instance_)
    {
        delete pMessage38;
        delete pMessage50;
        delete pMessage58;
        delete pMessage80;
        delete pMessage88;
        delete pMessage90;
        delete pMessage98;
    }
    if (nUnknownCapacity >= 0)
    {
        void* pMemory = pUnknownData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    pVtbl = g_000000014167F0C8;
}
