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
extern const char g_00000001417F1560[];   // 0x00000001417F1560
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

void sub_0000000140AA96B0(void* pMember);   // 0x0000000140AA96B0

// The base message: its destructor leaves the base vtable.
struct Base_1412A58B0
{
    const void* pVtbl;   // 0x00
    char aBaseData[0x28];   // 0x08

    ~Base_1412A58B0()
    {
        sub_0000000140AA96B0(aBaseData);
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 1 string field(s).
struct Message_1412A58B0 : Base_1412A58B0
{
    char aMetadata[0x10];             // 0x30
    ProtoString_1413B9650* pString;   // 0x40

    // Deletes each string that is not the shared empty one.
    ~Message_1412A58B0()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the first string check
        if (pString != g_0000000141DEAF58)
        {
            pVtbl = g_00000001417F1560;
            delete pString;
        }
        else
            pVtbl = g_00000001417F1560;
        sub_0000000140A7CCF0(aMetadata);
    }
};

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x00000001412A58B0
Message_1412A58B0* sub_00000001412A58B0(Message_1412A58B0* pMessage, unsigned int nFlags)
{
    pMessage->~Message_1412A58B0();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pMessage);
    }
    return pMessage;
}
