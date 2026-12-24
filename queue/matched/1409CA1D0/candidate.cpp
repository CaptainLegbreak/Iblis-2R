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

struct Owned_1409CA1D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Object_1409CA1D0
{
    const void* pVtbl;                  // 0x00
    char _unk0x08[0x28];
    Owned_1409CA1D0* pOwned30;          // 0x30
    char _unk0x38[0x20];
    Owned_1409CA1D0* pOwned58;          // 0x58
};

extern const char g_000000014167CB80[];   // 0x000000014167CB80
struct Object_1409CA950;
void sub_00000001409CA950(Object_1409CA950* self);   // 0x00000001409CA950

// Scalar deleting destructor (compiler-made in the original): releases both owned objects, runs the base destructor, then frees the object when asked to.
// 0x00000001409CA1D0
Object_1409CA1D0* sub_00000001409CA1D0(Object_1409CA1D0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014167CB80;
    if (pThis->pOwned58)
    {
        pThis->pOwned58->Release();
        pThis->pOwned58 = nullptr;
    }
    if (pThis->pOwned30)
    {
        pThis->pOwned30->Release();
        pThis->pOwned30 = nullptr;
    }
    sub_00000001409CA950((Object_1409CA950*)pThis);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
