// iblis: eh:sc
// Scalar deleting destructor: destroys the reader it holds, then the base part.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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
        _ReadWriteBarrier();   // non-original: keeps the two stores in this order
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001416898D0[];   // 0x00000001416898D0
struct Reader_140AAA790
{
    IAllocator* pAllocator;                 // 0x00
    char unk0x08[0x70];
    void* pData;                            // 0x78
    char unk0x80[4];
    int nSize;                              // 0x84
    char unk0x88[0xC];
    int n94;                                // 0x94
};
void sub_0000000140B4D8E0(Reader_140AAA790* pReader);   // 0x0000000140B4D8E0
// iblis: differs this unit's own view of the types; same registers and sizes
struct Object_140AA9FE0;
void sub_0000000140AA9FE0(Object_140AA9FE0* pObject) noexcept;   // 0x0000000140AA9FE0

struct Object_140AA9FE0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x88];
    Reader_140AAA790 tReader;             // 0x90
};

// 0x0000000140AAA790
Object_140AA9FE0* sub_0000000140AAA790(Object_140AA9FE0* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_00000001416898D0;
    Reader_140AAA790* pReader = &pObject->tReader;
    pReader->n94 = 0;
    sub_0000000140B4D8E0(pReader);
    if (pReader->pData)
    {
        pReader->pAllocator->Free(pReader->pData);
        pReader->pData = nullptr;
    }
    pReader->nSize = 0;
    sub_0000000140AA9FE0(pObject);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
