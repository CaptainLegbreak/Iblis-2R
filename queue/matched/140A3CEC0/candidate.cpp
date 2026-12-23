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

struct Owned_140A3CEC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Object_140A3CEC0
{
    const void* pVtbl;                  // 0x00
    char _unk0x08[0x28];
    Owned_140A3CEC0* pOwned30;          // 0x30
    char _unk0x38[0x20];
    Owned_140A3CEC0* pOwned58;          // 0x58
};

extern const char g_0000000141769DA8[];   // 0x0000000141769DA8
struct Object_140A3D640;
void sub_0000000140A3D640(Object_140A3D640* self);   // 0x0000000140A3D640

// Scalar deleting destructor (compiler-made in the original): releases both owned objects, runs the base destructor, then frees the object when asked to.
// 0x0000000140A3CEC0
Object_140A3CEC0* sub_0000000140A3CEC0(Object_140A3CEC0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141769DA8;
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
    sub_0000000140A3D640((Object_140A3D640*)pThis);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
