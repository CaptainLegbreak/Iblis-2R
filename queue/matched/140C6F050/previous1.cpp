struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_0000000141791568[];   // 0x0000000141791568

struct IDeletable_140C6F050
{
    virtual void DeletingDestructor(unsigned int nFlags);   // 0x00
};

struct Item_140C6F050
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

inline Item_140C6F050* Construct_140C6F050(Item_140C6F050* p)
{
    p->p10 = 0;
    p->p18 = 0;
    p->p20 = 0;
    p->n28 = 0;
    p->nSize = 0;
    p->pData = p->aBuffer;
    p->nKind = 0xE;
    p->pVtbl = g_0000000141791568;
    p->pData[0] = 0;
    p->nCapacity = 0x8000000000000010ull;
    return p;
}

struct Owner_140C6F050
{
    char pad00[0x40];
    IDeletable_140C6F050* pItem;            // 0x40
};

// Replaces the owned item at 0x40 with a new empty one (kind 14), deleting the old one.
// 0x0000000140C6F050
void sub_0000000140C6F050(Owner_140C6F050* pThis)
{
    void* pMemory = GetAllocator()->Allocate(0x60, 0x10);
    Item_140C6F050* pItem = pMemory ? Construct_140C6F050((Item_140C6F050*)pMemory) : nullptr;
    IDeletable_140C6F050* pOld = pThis->pItem;
    pThis->pItem = (IDeletable_140C6F050*)pItem;
    if (pOld)
        pOld->DeletingDestructor(1);
}
