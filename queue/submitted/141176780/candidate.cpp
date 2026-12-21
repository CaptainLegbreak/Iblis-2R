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
extern const char g_00000001417CA948[];   // 0x00000001417CA948
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_141176780(ProtoString_1413B9650* text)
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

struct Owned_141176780
{
    virtual void Destroy(unsigned int nFlags);
};
struct Settings_141177410;
extern Settings_141177410* default_instance_;   // 0x0000000141E0F918
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Message_141176780
{
    const void* vptr;
    void* pUnknown;
    char _unk0x10[8];
    ProtoString_1413B9650* p18;
    Owned_141176780* p20;
    char _unk0x28[8];
    ProtoString_1413B9650* p30;
    ProtoString_1413B9650* p38;
};

// Destroy the strings and release the message if requested.
// 0x0000000141176780
Message_141176780* sub_0000000141176780(Message_141176780* pThis, unsigned int nFlags)
{
    pThis->vptr = g_00000001417CA948;
    DestroyString_141176780(pThis->p18);
    DestroyString_141176780(pThis->p30);
    DestroyString_141176780(pThis->p38);
    if (pThis != reinterpret_cast<Message_141176780*>(default_instance_))
    {
        if (pThis->p20)
            pThis->p20->Destroy(1);
    }
    sub_0000000140A7CCF0(&pThis->pUnknown);
    pThis->vptr = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
