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
extern const char g_0000000141703EF8[];   // 0x0000000141703EF8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_14121FD30(ProtoString_14132B2C0* text)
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

struct Owned_14121FD30
{
    virtual void Destroy(unsigned int nFlags);
};
struct Deletable_000000014121F930;
extern Deletable_000000014121F930* Invitation_default_instance_;   // 0x0000000141D21260
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
void sub_0000000140A2F860(void* p0);   // 0x0000000140A2F860

struct Message_14121FD30
{
    const void* vptr;
    char aFields[0x28];
    void* pUnknown;
    char _unk0x38[0x10];
    Owned_14121FD30* p48;
    Owned_14121FD30* p50;
    ProtoString_14132B2C0* p58;
    ProtoString_14132B2C0* p60;
    ProtoString_14132B2C0* p68;
};

// Destroy the strings and release the message if requested.
// 0x000000014121FD30
Message_14121FD30* sub_000000014121FD30(Message_14121FD30* pThis, unsigned int nFlags)
{
    pThis->vptr = g_0000000141703EF8;
    DestroyString_14121FD30(pThis->p58);
    DestroyString_14121FD30(pThis->p60);
    DestroyString_14121FD30(pThis->p68);
    if (pThis != reinterpret_cast<Message_14121FD30*>(Invitation_default_instance_))
    {
        if (pThis->p48)
            pThis->p48->Destroy(1);
        if (pThis->p50)
            pThis->p50->Destroy(1);
    }
    sub_0000000140A02FE0(&pThis->pUnknown);
    sub_0000000140A2F860(pThis->aFields);
    pThis->vptr = g_000000014167F0C8;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
