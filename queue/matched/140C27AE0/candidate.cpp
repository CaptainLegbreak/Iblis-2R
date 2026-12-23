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
struct Record_1404CD7B0
{
    ~Record_1404CD7B0();   // 0x00000001404CD7B0
};

struct Owner_140C27AE0
{
    char pad00[0x10];
    void* pObject;                          // 0x10
};

// Destroys and frees the owned object (an inlined delete).
// 0x0000000140C27AE0
void sub_0000000140C27AE0(Owner_140C27AE0* pOwner)
{
    void* pObject = pOwner->pObject;
    if (pObject)
    {
        ((Record_1404CD7B0*)pObject)->~Record_1404CD7B0();
        GetAllocator()->Free(pObject);
    }
}
