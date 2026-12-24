struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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

struct Buffer_140BF3480
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10 (negative: not owned)

    ~Buffer_140BF3480()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

extern const char g_0000000141645A60[];   // 0x0000000141645A60

struct Object_140BF3480
{
    const void* volatile pVtbl;             // 0x00
    char a08[0x30];
    Buffer_140BF3480 tFirst;                // 0x38
    char a50[0x10];
    Buffer_140BF3480 tSecond;               // 0x60
    char a78[0x28];
    Buffer_140BF3480 tThird;                // 0xA0
};

// Scalar deleting destructor: frees the three owned buffers (last first), restores the base vtable, then frees
// the object when asked.
// 0x0000000140BF3480
Object_140BF3480* sub_0000000140BF3480(Object_140BF3480* pThis, unsigned int nFlags)
{
    pThis->tThird.~Buffer_140BF3480();
    pThis->tSecond.~Buffer_140BF3480();
    pThis->tFirst.~Buffer_140BF3480();
    pThis->pVtbl = g_0000000141645A60;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
