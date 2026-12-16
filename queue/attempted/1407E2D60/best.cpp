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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_000000014171B3F0[];   // 0x000000014171B3F0

struct Object_1407E2D60
{
    const void* pVtbl;          // 0x00
    char unk0x08[0x30];
    void* pBuffer;              // 0x38
};

// Scalar deleting destructor: frees the buffer through the default allocator, drops to the base vtable,
// then frees the object itself when asked.
// 0x00000001407E2D60
Object_1407E2D60* sub_00000001407E2D60(Object_1407E2D60* pObject, unsigned int nFlags)
{
    void* pBuffer = pObject->pBuffer;
    IAllocator* pAllocator = GetAllocator();
    if (pBuffer)
        pAllocator->Free(pBuffer);
    IAllocator* pDelete = g_0000000141F2E780;   // non-original: the global read before the vtable store, as the original does
    pObject->pVtbl = g_000000014171B3F0;
    if (nFlags & 1)
    {
        if (!pDelete)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            pDelete = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
            g_0000000141F2E780 = pDelete;
        }
        pDelete->Free(pObject);
    }
    return pObject;
}
