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

extern const char g_0000000141820E88[];   // 0x0000000141820E88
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

struct Object_14151D110
{
    const void* pVtbl;          // 0x00
    Buffer_14142B700 tBuffer;   // 0x08
};

void sub_000000014151D1B0(Object_14151D110* pThis);   // 0x000000014151D1B0

// Scalar deleting destructor in the Object_14142B700 family: sets its own vtable, runs its teardown at 0x14151D1B0, frees the owned buffer, restores the base vtable, then frees itself on bit 0.
// 0x000000014151D110
Object_14151D110* sub_000000014151D110(Object_14151D110* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141820E88;
    sub_000000014151D1B0(pThis);
    pThis->tBuffer.~Buffer_14142B700();
    pThis->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
