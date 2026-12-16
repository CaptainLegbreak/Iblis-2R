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

void sub_0000000140F49EC0(void* pOwner, void* pBuffer, int nSize);   // 0x0000000140F49EC0
extern const char g_00000001417B0100[];   // 0x00000001417B0100

struct Holder_140F499F0
{
    const void* pVtbl;    // 0x00
    char unk0x08[0x08];
    void* pBuffer;        // 0x10
    int nSize;            // 0x18
    char unk0x1C[0x04];
    void* pOwner;         // 0x20
};

// 0x0000000140F499F0
Holder_140F499F0* sub_0000000140F499F0(Holder_140F499F0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417B0100;
    if (pThis->pBuffer)
    {
        sub_0000000140F49EC0(pThis->pOwner, pThis->pBuffer, pThis->nSize);
        pThis->pOwner = 0;
        pThis->pBuffer = 0;
        pThis->nSize = 0;
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
