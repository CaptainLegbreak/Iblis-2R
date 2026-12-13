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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_00000001417CAF78[];   // 0x00000001417CAF78
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Message_141189CB0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    void* pField;                           // 0x10
    void* pUnused18;                        // 0x18
    int n20;                                // 0x20
};
void sub_0000000141189DB0(Message_141189CB0* pThis);   // 0x0000000141189DB0

// Scalar deleting destructor of the protobuf message built by 0x141189D30: clears it when +0x20 is set, destroys its
// metadata, resets the vtable to the base's, then frees through the default allocator when bit 0 is set.
// 0x0000000141189CB0
Message_141189CB0* sub_0000000141189CB0(Message_141189CB0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417CAF78;
    if (pThis->n20)
        sub_0000000141189DB0(pThis);
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
