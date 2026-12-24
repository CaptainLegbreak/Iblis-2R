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

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_141203E60(ProtoString_14132B2C0* text)
{
    if (text != g_0000000141CFBD30 && text)
    {
        if (text->nCapacity >= 0)
        {
            auto data = text->pData;
            sub_0000000140B3AC60()->Free(data);
        }
        GetAllocator()->Free(text);
    }
}

struct Message_141203E60
{
    const void* vptr;                       // 0x00
    char aMetadata[0x10];                   // 0x08
    ProtoString_14132B2C0* p18;             // 0x18
    ProtoString_14132B2C0* p20;             // 0x20
    ProtoString_14132B2C0* p28;             // 0x28
    ProtoString_14132B2C0* p30;             // 0x30
    ProtoString_14132B2C0* pValue;          // 0x38, a oneof of two strings (cases 10 and 11)
    int nValueCase;                         // 0x40

    void ClearValue();
    void SharedDtor();
};

inline void Message_141203E60::ClearValue()
{
    switch (nValueCase)
    {
    case 10:
        delete pValue;
        break;
    case 11:
        delete pValue;
        break;
    }
    nValueCase = 0;
}

// Generated message SharedDtor: frees the owned string fields and clears the oneof.
// 0x0000000141203E60
void Message_141203E60::SharedDtor()
{
    DestroyString_141203E60(p18);
    DestroyString_141203E60(p20);
    DestroyString_141203E60(p28);
    DestroyString_141203E60(p30);
    if (nValueCase != 0)
        ClearValue();
}
