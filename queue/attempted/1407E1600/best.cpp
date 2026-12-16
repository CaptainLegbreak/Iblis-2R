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

struct Element_1407E1600
{
    virtual ~Element_1407E1600();
};

struct Owner_1407E1600
{
    char unk0x00[0x30];
    Element_1407E1600** pData;   // 0x30
    int nCapacity;               // 0x38
    int nCount;                  // 0x3C
};

// Deletes every owned element, then frees the pointer array.
// 0x00000001407E1600
void sub_00000001407E1600(Owner_1407E1600* pOwner)
{
    Element_1407E1600** pData = pOwner->pData;
    int nCount = pOwner->nCount;
    if (nCount > 0)
    {
        for (Element_1407E1600** ppElement = pData; ppElement != pData + nCount; ++ppElement)
            delete *ppElement;
        pData = pOwner->pData;
    }
    IAllocator* pAllocator = GetAllocator();
    if (pData)
        pAllocator->Free(pData);
}
