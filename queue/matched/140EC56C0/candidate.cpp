// Scalar deleting destructor: sets the class's vtable, releases the buffer through its owner when it has one and
// forgets it, then frees the object when bit 0 of the flags is set.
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

void sub_0000000140EC5B90(void* pOwner, void* pBuffer, int nSize);   // 0x0000000140EC5B90
extern const char g_00000001416C2B00[];   // 0x00000001416C2B00

struct Holder_140EC56C0
{
    const void* pVtbl;    // 0x00
    char unk0x08[0x08];
    void* pBuffer;        // 0x10
    int nSize;            // 0x18
    char unk0x1C[0x04];
    void* pOwner;         // 0x20
};

// 0x0000000140EC56C0
Holder_140EC56C0* sub_0000000140EC56C0(Holder_140EC56C0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416C2B00;
    if (pThis->pBuffer)
    {
        sub_0000000140EC5B90(pThis->pOwner, pThis->pBuffer, pThis->nSize);
        pThis->pOwner = 0;
        pThis->pBuffer = 0;
        pThis->nSize = 0;
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
