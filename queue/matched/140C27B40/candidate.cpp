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
struct Object_00000001404CD880;
void sub_00000001404CD880(Object_00000001404CD880* pObject);   // 0x00000001404CD880

struct Owner_140C27B40
{
    char pad00[0x10];
    void* pObject;                          // 0x10
};

// Destroys and frees the owned object (an inlined delete).
// 0x0000000140C27B40
void sub_0000000140C27B40(Owner_140C27B40* pOwner)
{
    void* pObject = pOwner->pObject;
    if (pObject)
    {
        sub_00000001404CD880((Object_00000001404CD880*)pObject);
        GetAllocator()->Free(pObject);
    }
}
