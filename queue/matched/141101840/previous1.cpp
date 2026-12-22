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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct D2Object141101C00Strc;
void sub_0000000141101C00(D2Object141101C00Strc* pObject);   // 0x0000000141101C00

struct Owner_141101840
{
    D2Object141101C00Strc* pObject;
};

// Move assignment of an owning pointer: takes the other's object, then destroys and frees the old one.
// 0x0000000141101840
Owner_141101840* sub_0000000141101840(Owner_141101840* pThis, Owner_141101840* pOther)
{
    D2Object141101C00Strc* pNew = pOther->pObject;
    pOther->pObject = nullptr;
    D2Object141101C00Strc* pOld = pThis->pObject;
    pThis->pObject = pNew;
    if (pOld)
    {
        sub_0000000141101C00(pOld);
        GetAllocator()->Free(pOld);
    }
    return pThis;
}
