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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_000000014175F4F8[];   // 0x000000014175F4F8

struct Buffer_14097C7D0
{
    const void* pVtbl;      // 0x00
    void* pData;            // 0x08
    long long nSize;        // 0x10
    long long nCapacity;    // 0x18
};

// Scalar deleting destructor: frees the buffer it owns, then itself when bit 0 is set.
// 0x000000014097C7D0
Buffer_14097C7D0* sub_000000014097C7D0(Buffer_14097C7D0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014175F4F8;
    if ((unsigned long long)pThis->nCapacity < 0x8000000000000000ull)
    {
        void* pData = pThis->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
