struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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

void sub_00000001413F34B0(void* pObject);   // 0x00000001413F34B0

struct Owner_1413F7260
{
    unsigned char aUnknown00[0x10];
    void* pObject;   // 0x10
};

// Destroys and frees the owned object.
// 0x00000001413F7260
void sub_00000001413F7260(Owner_1413F7260* pOwner)
{
    void* pObject = pOwner->pObject;
    if (pObject)
    {
        sub_00000001413F34B0(pObject);
        GetAllocator()->Free(pObject);
    }
}
