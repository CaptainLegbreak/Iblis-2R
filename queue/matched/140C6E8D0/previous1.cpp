struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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

struct Buffer_140C6E8D0
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10 (negative: not owned)

    ~Buffer_140C6E8D0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

extern const char g_00000001417320E0[];   // 0x00000001417320E0

struct Object_140C6E8D0
{
    const void* volatile pVtbl;             // 0x00
    char a08[0x30];
    Buffer_140C6E8D0 tFirst;                // 0x38
    char a50[0x10];
    Buffer_140C6E8D0 tSecond;               // 0x60
    char a78[0x28];
    Buffer_140C6E8D0 tThird;                // 0xA0
};

// Scalar deleting destructor: frees the three owned buffers (last first), restores the base vtable, then frees
// the object when asked.
// 0x0000000140C6E8D0
Object_140C6E8D0* sub_0000000140C6E8D0(Object_140C6E8D0* pThis, unsigned int nFlags)
{
    pThis->tThird.~Buffer_140C6E8D0();
    pThis->tSecond.~Buffer_140C6E8D0();
    pThis->tFirst.~Buffer_140C6E8D0();
    pThis->pVtbl = g_00000001417320E0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
