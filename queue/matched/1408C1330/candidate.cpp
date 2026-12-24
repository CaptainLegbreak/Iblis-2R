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

struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis, int nId, void* pPayload);   // 0x00000001409A3300
struct Owner_14088FB00
{
    void Add(void* pItem);   // 0x000000014088FB00
};

extern Registry_1409A3300 g_0000000141C1D818;   // 0x0000000141C1D818
extern char g_0000000141C1C7A8[];   // 0x0000000141C1C7A8
extern void* g_0000000141CFB920;   // 0x0000000141CFB920

struct Object_1408C1330
{
    char unk0x00[0x08];
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    void* pThird;                           // 0x18
    char unk0x20[0x38 - 0x20];
    void* pPayload;                         // 0x38
};

// Frees the object: queues its payload (id 2) and the shared pending one (id 0) on the registry, drops its three
// table entries, then gives its memory back to the allocator.
// 0x00000001408C1330
void sub_00000001408C1330(void* pContext, Object_1408C1330* pObject)
{
    if (!pObject)
        return;
    sub_00000001409A3300(&g_0000000141C1D818, 2, pObject->pPayload);
    ((Owner_14088FB00*)g_0000000141C1C7A8)->Add(pObject->pFirst);
    ((Owner_14088FB00*)g_0000000141C1C7A8)->Add(pObject->pSecond);
    ((Owner_14088FB00*)g_0000000141C1C7A8)->Add(pObject->pThird);
    if (g_0000000141CFB920)
    {
        sub_00000001409A3300(&g_0000000141C1D818, 0, g_0000000141CFB920);
        g_0000000141CFB920 = nullptr;
    }
    GetAllocator()->Free(pObject);
}
