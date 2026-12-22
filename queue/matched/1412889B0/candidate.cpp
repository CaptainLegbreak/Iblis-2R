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

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_1412889B0(ProtoString_1413B9650* text)
{
    if (text != g_0000000141DEAF58 && text)
    {
        if (text->nCapacity >= 0)
        {
            auto data = text->pData;
            sub_0000000140BB4BD0()->Free(data);
        }
        GetAllocator()->Free(text);
    }
}

struct Message_1412889B0
{
    const void* vptr;                       // 0x00
    char aMetadata[0x10];                   // 0x08
    ProtoString_1413B9650* p18;             // 0x18
    ProtoString_1413B9650* p20;             // 0x20
    ProtoString_1413B9650* p28;             // 0x28
    ProtoString_1413B9650* p30;             // 0x30
    ProtoString_1413B9650* pValue;          // 0x38, a oneof of two strings (cases 10 and 11)
    int nValueCase;                         // 0x40

    void ClearValue();
    void SharedDtor();
};

inline void Message_1412889B0::ClearValue()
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
// 0x00000001412889B0
void Message_1412889B0::SharedDtor()
{
    DestroyString_1412889B0(p18);
    DestroyString_1412889B0(p20);
    DestroyString_1412889B0(p28);
    DestroyString_1412889B0(p30);
    if (nValueCase != 0)
        ClearValue();
}
