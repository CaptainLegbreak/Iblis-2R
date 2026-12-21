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
extern const char g_00000001417CADB0[];   // 0x00000001417CADB0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Element_140724520
{
    virtual void Destroy(unsigned int nFlags);
};

struct Array_140724520
{
    Element_140724520** ppData;             // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
};

void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

// The base message: its destructor leaves the base vtable.
struct Base_1411808A0
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_1411808A0()
    {
        sub_0000000140A7CCF0(aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 1 string field(s).
struct Message_1411808A0 : Base_1411808A0
{
    char _unk0x18[8];
    ProtoString_1413B9650* pString;   // 0x20
    Array_140724520 tItems;           // 0x28

    // Deletes each string that is not the shared empty one.
    ~Message_1411808A0()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the first string check
        if (pString != g_0000000141DEAF58)
        {
            pVtbl = g_00000001417CADB0;
            delete pString;
        }
        else
            pVtbl = g_00000001417CADB0;
        sub_0000000140724520(&tItems);
    }
};

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x00000001411808A0
Message_1411808A0* sub_00000001411808A0(Message_1411808A0* pMessage, unsigned int nFlags)
{
    pMessage->~Message_1411808A0();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pMessage);
    }
    return pMessage;
}
