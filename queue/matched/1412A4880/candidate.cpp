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
extern const char g_00000001417F15F8[];   // 0x00000001417F15F8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_1412A4880(ProtoString_1413B9650* text)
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

struct Owned_1412A4880
{
    virtual void Destroy(unsigned int nFlags);
};
struct Deletable_00000001412A4480;
extern Deletable_00000001412A4480* Invitation_default_instance_;   // 0x0000000141E10488
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
void sub_0000000140AA96B0(void* p0);   // 0x0000000140AA96B0

struct Message_1412A4880
{
    const void* vptr;
    char aFields[0x28];
    void* pUnknown;
    char _unk0x38[0x10];
    Owned_1412A4880* p48;
    Owned_1412A4880* p50;
    ProtoString_1413B9650* p58;
    ProtoString_1413B9650* p60;
    ProtoString_1413B9650* p68;
};

// Destroy the strings and release the message if requested.
// 0x00000001412A4880
Message_1412A4880* sub_00000001412A4880(Message_1412A4880* pThis, unsigned int nFlags)
{
    pThis->vptr = g_00000001417F15F8;
    DestroyString_1412A4880(pThis->p58);
    DestroyString_1412A4880(pThis->p60);
    DestroyString_1412A4880(pThis->p68);
    if (pThis != reinterpret_cast<Message_1412A4880*>(Invitation_default_instance_))
    {
        if (pThis->p48)
            pThis->p48->Destroy(1);
        if (pThis->p50)
            pThis->p50->Destroy(1);
    }
    sub_0000000140A7CCF0(&pThis->pUnknown);
    sub_0000000140AA96B0(pThis->aFields);
    pThis->vptr = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
