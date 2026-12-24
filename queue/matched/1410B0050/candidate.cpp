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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}


extern const char g_00000001416FE6C8[];   // 0x00000001416FE6C8

struct Sub_1410B0050
{
    const void* pVtbl;            // 0x00
    void* p08;                    // 0x08
    void* p10;                    // 0x10
    void* p18;                    // 0x18
    void* p20;                     // 0x20

    Sub_1410B0050() : pVtbl(g_00000001416FE6C8), p08(0), p10(0), p18(0), p20(0)
    {
    }
};

struct Message_1410B0050
{
    char unk0x00[0x10];
    unsigned int nHasBits;        // 0x10
    char unk0x14[0x0C];
    Sub_1410B0050* pSub;          // 0x20
};

// 0x00000001410B0050
Sub_1410B0050* sub_00000001410B0050(Message_1410B0050* pThis)
{
    pThis->nHasBits |= 2;
    if (!pThis->pSub)
    {
        void* pMemory = GetAllocator()->Alloc(0x28, 0x10);
        pThis->pSub = pMemory ? new (pMemory) Sub_1410B0050() : 0;
    }
    return pThis->pSub;
}
