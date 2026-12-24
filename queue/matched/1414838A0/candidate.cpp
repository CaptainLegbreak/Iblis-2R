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

// A generated message with 8 string fields.
struct Message_1414838A0
{
    char aPad00[0x38];   // 0x00
    ProtoString_14132B2C0* pString38;   // 0x38
    ProtoString_14132B2C0* pString40;   // 0x40
    ProtoString_14132B2C0* pString48;   // 0x48
    ProtoString_14132B2C0* pString50;   // 0x50
    ProtoString_14132B2C0* pString58;   // 0x58
    ProtoString_14132B2C0* pString60;   // 0x60
    ProtoString_14132B2C0* pString68;   // 0x68
    ProtoString_14132B2C0* pString70;   // 0x70

    void SharedDtor();
};

// Frees the strings of its own that the message holds.
// 0x00000001414838A0
void Message_1414838A0::SharedDtor()
{
    if (pString38 != g_0000000141CFBD30)
        delete pString38;
    if (pString40 != g_0000000141CFBD30)
        delete pString40;
    if (pString48 != g_0000000141CFBD30)
        delete pString48;
    if (pString50 != g_0000000141CFBD30)
        delete pString50;
    if (pString58 != g_0000000141CFBD30)
        delete pString58;
    if (pString60 != g_0000000141CFBD30)
        delete pString60;
    if (pString68 != g_0000000141CFBD30)
        delete pString68;
    if (pString70 != g_0000000141CFBD30)
        delete pString70;
}
