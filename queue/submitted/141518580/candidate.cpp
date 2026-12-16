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

extern const char g_0000000141820688[];   // 0x0000000141820688
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Buffer_14142B700
{
    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10, negative: storage not owned
    ~Buffer_14142B700()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

void sub_000000014142B7A0(struct Object_14142B700* pThis);   // 0x000000014142B7A0

struct Object_14142B700
{
    const void* pVtbl;          // 0x00
    Buffer_14142B700 tBuffer;   // 0x08
};

// Scalar deleting destructor of a sibling class sharing the 0x14142B7A0 teardown: sets its own vtable, runs the shared destructor, frees the owned buffer, restores the base vtable, then frees itself on bit 0.
// 0x0000000141518580
Object_14142B700* sub_0000000141518580(Object_14142B700* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141820688;
    sub_000000014142B7A0(pThis);
    pThis->tBuffer.~Buffer_14142B700();
    pThis->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
