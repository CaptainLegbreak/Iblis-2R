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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis, int nId, void* pPayload);   // 0x0000000140A15F10
struct Owner_1409010A0
{
    void Add(void* pItem);   // 0x00000001409010A0
};

extern char g_0000000141D0C9E8[];   // 0x0000000141D0C9E8
extern char g_0000000141D0B978[];   // 0x0000000141D0B978
extern void* g_0000000141DEAF30;   // 0x0000000141DEAF30

struct Object_140932BA0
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
// 0x0000000140932BA0
void sub_0000000140932BA0(void* pContext, Object_140932BA0* pObject)
{
    if (!pObject)
        return;
    sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 2, pObject->pPayload);
    ((Owner_1409010A0*)g_0000000141D0B978)->Add(pObject->pFirst);
    ((Owner_1409010A0*)g_0000000141D0B978)->Add(pObject->pSecond);
    ((Owner_1409010A0*)g_0000000141D0B978)->Add(pObject->pThird);
    if (g_0000000141DEAF30)
    {
        sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 0, g_0000000141DEAF30);
        g_0000000141DEAF30 = nullptr;
    }
    GetAllocator()->Free(pObject);
}
