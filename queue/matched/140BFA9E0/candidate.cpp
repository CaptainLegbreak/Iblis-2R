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
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

extern const char g_00000001416A0DC0[];   // 0x00000001416A0DC0

struct Deletable_140BFA9E0
{
    virtual void Delete(unsigned int nFlags);
};

struct Item_140BFA9E0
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
    char aInline[0x2E88 - 0x48];               // 0x48

};

inline Item_140BFA9E0* Construct_140BFA9E0(Item_140BFA9E0* p)
{
    p->p10 = 0;
    p->nKind = 0xB;
    p->pVtbl = g_00000001416A0DC0;
    p->p18 = 0;
    p->p20 = 0;
    p->n28 = 0;
    p->nLength = 0;
    p->pText = p->aInline;
    p->nCapacity = 0x8000000000000028ull;
    return p;
}

struct Owner_140BFA9E0
{
    char unk0x00[0x40];
    Deletable_140BFA9E0* pItem;                   // 0x40
    bool bDirty;                            // 0x48
};

// Marks the owner dirty and replaces its item at 0x40 with a new one, deleting the old item.
// 0x0000000140BFA9E0
void sub_0000000140BFA9E0(Owner_140BFA9E0* pOwner)
{
    pOwner->bDirty = true;
    void* pMemory = GetAllocator()->Alloc(sizeof(Item_140BFA9E0), 0x10);
    Item_140BFA9E0* pNew = pMemory ? Construct_140BFA9E0((Item_140BFA9E0*)pMemory) : nullptr;
    Deletable_140BFA9E0* pOld = pOwner->pItem;
    pOwner->pItem = reinterpret_cast<Deletable_140BFA9E0*>(pNew);
    if (pOld)
        pOld->Delete(1);
}
