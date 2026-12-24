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
struct Object_140647100
{
    ~Object_140647100();   // 0x0000000140647100
};

struct Owner_140BACCB0
{
    char pad00[0x10];
    void* pObject;                          // 0x10
};

// Destroys and frees the owned object (an inlined delete).
// 0x0000000140BACCB0
void sub_0000000140BACCB0(Owner_140BACCB0* pOwner)
{
    void* pObject = pOwner->pObject;
    if (pObject)
    {
        ((Object_140647100*)pObject)->~Object_140647100();
        GetAllocator()->Free(pObject);
    }
}
