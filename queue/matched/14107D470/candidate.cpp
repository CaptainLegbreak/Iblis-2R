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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct D2Object14107D840Strc;
void sub_000000014107D840(D2Object14107D840Strc* pObject);   // 0x000000014107D840

struct Owner_14107D470
{
    D2Object14107D840Strc* pObject;
};

// Move assignment of an owning pointer: takes the other's object, then destroys and frees the old one.
// 0x000000014107D470
Owner_14107D470* sub_000000014107D470(Owner_14107D470* pThis, Owner_14107D470* pOther)
{
    D2Object14107D840Strc* pNew = pOther->pObject;
    pOther->pObject = nullptr;
    D2Object14107D840Strc* pOld = pThis->pObject;
    pThis->pObject = pNew;
    if (pOld)
    {
        sub_000000014107D840(pOld);
        GetAllocator()->Free(pOld);
    }
    return pThis;
}
