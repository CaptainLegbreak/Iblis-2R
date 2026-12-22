// Scalar deleting destructor: drops the row it points to, when that row is in use.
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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141732528[];   // 0x0000000141732528
struct Row_14034CB00
{
    char unk0x00[0x1C];
    int nUses;                              // 0x1C
};
void STATLIST_FreeStatList(unsigned char nVersion, Row_14034CB00* pRow);   // 0x0000000140253270
// iblis: differs this unit's own view of the types; same registers and sizes

struct Object_14034CB00
{
    const void* pVtbl;                      // 0x00
    unsigned char nVersion;                 // 0x08
    Row_14034CB00* pRow;                  // 0x10
};

// 0x000000014034CB00
Object_14034CB00* sub_000000014034CB00(Object_14034CB00* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141732528;
    if (pObject->pRow && pObject->pRow->nUses >= 0)
        STATLIST_FreeStatList(pObject->nVersion, pObject->pRow);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
