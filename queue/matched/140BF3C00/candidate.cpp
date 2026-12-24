struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001416A3FC0[];   // 0x00000001416A3FC0

struct IDeletable_140BF3C00
{
    virtual void DeletingDestructor(unsigned int nFlags);   // 0x00
};

struct Item_140BF3C00
{
    const void* pVtbl;                      // 0x00
    int nKind;                              // 0x08
    char pad0C[4];
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    char pad2C[4];
    char* pData;                            // 0x30 (a string with a 16-byte inline buffer)
    unsigned long long nSize;               // 0x38
    unsigned long long nCapacity;           // 0x40 (top bit: storage not owned)
    char aBuffer[0x10];                     // 0x48
    char pad58[8];
};

inline Item_140BF3C00* Construct_140BF3C00(Item_140BF3C00* p)
{
    p->p10 = 0;
    p->p18 = 0;
    p->p20 = 0;
    p->n28 = 0;
    p->nSize = 0;
    p->pData = p->aBuffer;
    p->nKind = 0xE;
    p->pVtbl = g_00000001416A3FC0;
    p->pData[0] = 0;
    p->nCapacity = 0x8000000000000010ull;
    return p;
}

struct Owner_140BF3C00
{
    char pad00[0x40];
    IDeletable_140BF3C00* pItem;            // 0x40
};

// Replaces the owned item at 0x40 with a new empty one (kind 14), deleting the old one.
// 0x0000000140BF3C00
void sub_0000000140BF3C00(Owner_140BF3C00* pThis)
{
    void* pMemory = GetAllocator()->Allocate(0x60, 0x10);
    Item_140BF3C00* pItem = pMemory ? Construct_140BF3C00((Item_140BF3C00*)pMemory) : nullptr;
    IDeletable_140BF3C00* pOld = pThis->pItem;
    pThis->pItem = (IDeletable_140BF3C00*)pItem;
    if (pOld)
        pOld->DeletingDestructor(1);
}
