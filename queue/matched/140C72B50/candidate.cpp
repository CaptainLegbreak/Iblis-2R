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
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

extern const char g_0000000141791820[];   // 0x0000000141791820

struct Deletable_140C72B50
{
    virtual void Delete(unsigned int nFlags);
};

struct Item_140C72B50
{
    const void* pVtbl;                      // 0x00
    int nKind;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    char* pText;                            // 0x30
    unsigned long long nLength;             // 0x38
    unsigned long long nCapacity;           // 0x40  top bit: pText is aInline
    char aInline[0xA848 - 0x48];               // 0x48

};

inline Item_140C72B50* Construct_140C72B50(Item_140C72B50* p)
{
    p->p10 = 0;
    p->nKind = 5;
    p->pVtbl = g_0000000141791820;
    p->p18 = 0;
    p->p20 = 0;
    p->n28 = 0;
    p->nLength = 0;
    p->pText = p->aInline;
    p->nCapacity = 0x8000000000000020ull;
    return p;
}

struct Owner_140C72B50
{
    char unk0x00[0x40];
    Deletable_140C72B50* pItem;                   // 0x40
    bool bDirty;                            // 0x48
    char unk0x49[0x61 - 0x49];
    bool bReady;                            // 0x61
};

// Marks the owner dirty and replaces its item at 0x40 with a new one, deleting the old item.
// 0x0000000140C72B50
void sub_0000000140C72B50(Owner_140C72B50* pOwner)
{
    pOwner->bReady = false;
    pOwner->bDirty = true;
    void* pMemory = GetAllocator()->Alloc(sizeof(Item_140C72B50), 0x10);
    Item_140C72B50* pNew = pMemory ? Construct_140C72B50((Item_140C72B50*)pMemory) : nullptr;
    Deletable_140C72B50* pOld = pOwner->pItem;
    pOwner->pItem = reinterpret_cast<Deletable_140C72B50*>(pNew);
    if (pOld)
        pOld->Delete(1);
}
