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

extern const char g_0000000141645DF8[];   // 0x0000000141645DF8
struct Row_1403018A0
{
    char unk0x00[0x1C];
    int nUses;                              // 0x1C
};
void STATLIST_FreeStatList(unsigned char nVersion, Row_1403018A0* pRow);   // 0x000000014020D610
// iblis: differs this unit's own view of the types; same registers and sizes

struct Object_1403018A0
{
    const void* pVtbl;                      // 0x00
    unsigned char nVersion;                 // 0x08
    Row_1403018A0* pRow;                  // 0x10
};

// 0x00000001403018A0
Object_1403018A0* sub_00000001403018A0(Object_1403018A0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141645DF8;
    if (pObject->pRow && pObject->pRow->nUses >= 0)
        STATLIST_FreeStatList(pObject->nVersion, pObject->pRow);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
