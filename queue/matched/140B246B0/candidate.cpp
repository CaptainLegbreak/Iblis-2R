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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        _ReadWriteBarrier();   // non-original: keeps the two stores in this order
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141776B28[];   // 0x0000000141776B28
struct Reader_140B246B0
{
    IAllocator* pAllocator;                 // 0x00
    char unk0x08[0x70];
    void* pData;                            // 0x78
    char unk0x80[4];
    int nSize;                              // 0x84
    char unk0x88[0xC];
    int n94;                                // 0x94
};
void sub_0000000140BC7C80(Reader_140B246B0* pReader);   // 0x0000000140BC7C80
// iblis: differs this unit's own view of the types; same registers and sizes
struct Object_140B23EB0;
void sub_0000000140B23EB0(Object_140B23EB0* pObject) noexcept;   // 0x0000000140B23EB0

struct Object_140B23EB0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x88];
    Reader_140B246B0 tReader;             // 0x90
};

// 0x0000000140B246B0
Object_140B23EB0* sub_0000000140B246B0(Object_140B23EB0* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_0000000141776B28;
    Reader_140B246B0* pReader = &pObject->tReader;
    pReader->n94 = 0;
    sub_0000000140BC7C80(pReader);
    if (pReader->pData)
    {
        pReader->pAllocator->Free(pReader->pData);
        pReader->pData = nullptr;
    }
    pReader->nSize = 0;
    sub_0000000140B23EB0(pObject);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
