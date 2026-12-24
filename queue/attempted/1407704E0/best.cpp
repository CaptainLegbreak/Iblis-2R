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
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

struct Element_1407704E0
{
    virtual ~Element_1407704E0();
};

struct Owner_1407704E0
{
    char unk0x00[0x30];
    Element_1407704E0** pData;   // 0x30
    int nCapacity;               // 0x38
    int nCount;                  // 0x3C
};

// Deletes every owned element, then frees the pointer array.
// 0x00000001407704E0
void sub_00000001407704E0(Owner_1407704E0* pOwner)
{
    Element_1407704E0** pData = pOwner->pData;
    int nCount = pOwner->nCount;
    if (nCount > 0)
    {
        for (Element_1407704E0** ppElement = pData; ppElement != pData + nCount; ++ppElement)
            delete *ppElement;
        pData = pOwner->pData;
    }
    IAllocator* pAllocator = GetAllocator();
    if (pData)
        pAllocator->Free(pData);
}
