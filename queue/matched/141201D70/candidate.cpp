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
extern const char g_0000000141700070[];   // 0x0000000141700070
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct SubMessage_141201D70
{
    virtual void* Delete(unsigned int nFlags);
};
struct Deletable_0000000141201820;
extern Deletable_0000000141201820* LogonRequest_default_instance_;   // 0x0000000141D21120
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// The base message: its destructor leaves the base vtable.
struct Base_141201D70
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_141201D70()
    {
        sub_0000000140A02FE0((void*)aMetadata);
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message.
struct Message_141201D70 : Base_141201D70
{
    ProtoString_14132B2C0* p18;   // 0x18
    char aPad20[0x8];
    ProtoString_14132B2C0* p28;   // 0x28
    SubMessage_141201D70* p30;   // 0x30

    ~Message_141201D70()
    {
        pVtbl = g_0000000141700070;
        if (p18 != g_0000000141CFBD30)
            delete p18;
        if (p28 != g_0000000141CFBD30)
            delete p28;
        if ((void*)this != (void*)LogonRequest_default_instance_)
        {
            if (p30)
                p30->Delete(1);
        }
    }
};

// The destructor.
// 0x0000000141201D70
void sub_0000000141201D70(Message_141201D70* pMessage)
{
    pMessage->~Message_141201D70();
}
