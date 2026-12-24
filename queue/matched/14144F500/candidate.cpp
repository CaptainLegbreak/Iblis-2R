#include <new>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Object_00000001414856B0
{
    Object_00000001414856B0();   // 0x00000001414856B0
};

inline void* NewObject_14144F500()
{
    void* pMemory = GetAllocator()->Alloc(0x50, 16);
    if (pMemory)
        return ((void*)new (pMemory) Object_00000001414856B0());
    return nullptr;
}

struct Message_14144F500
{
    char unk0x00[0x30];
    unsigned int nHasBits;                      // 0x30
    char unk0x34[0x50 - 0x34];
    void* pField;                               // 0x50
};

// Marks the sub-message field present and creates it on first use.
// 0x000000014144F500
void* sub_000000014144F500(Message_14144F500* pMessage)
{
    pMessage->nHasBits |= 8;
    if (!pMessage->pField)
        pMessage->pField = NewObject_14144F500();
    return pMessage->pField;
}
