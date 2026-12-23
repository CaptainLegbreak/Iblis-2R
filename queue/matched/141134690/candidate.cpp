// Returns the message's sub-message at 0x20, creating an empty one on the default heap first when it has none;
// marks the field present.
#include <new>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}


extern const char g_00000001417EBCE8[];   // 0x00000001417EBCE8

struct Sub_141134690
{
    const void* pVtbl;            // 0x00
    void* p08;                    // 0x08
    void* p10;                    // 0x10
    void* p18;                    // 0x18
    void* p20;                     // 0x20

    Sub_141134690() : pVtbl(g_00000001417EBCE8), p08(0), p10(0), p18(0), p20(0)
    {
    }
};

struct Message_141134690
{
    char unk0x00[0x10];
    unsigned int nHasBits;        // 0x10
    char unk0x14[0x0C];
    Sub_141134690* pSub;          // 0x20
};

// 0x0000000141134690
Sub_141134690* sub_0000000141134690(Message_141134690* pThis)
{
    pThis->nHasBits |= 2;
    if (!pThis->pSub)
    {
        void* pMemory = GetAllocator()->Alloc(0x28, 0x10);
        pThis->pSub = pMemory ? new (pMemory) Sub_141134690() : 0;
    }
    return pThis->pSub;
}
