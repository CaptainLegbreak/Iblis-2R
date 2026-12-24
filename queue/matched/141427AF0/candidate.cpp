// Scalar deleting destructor shape: frees the byte vector at 0x10, deletes the owned object at 0x08, and when asked
// gives the object itself back to the default allocator.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0

struct Owned_141427AF0
{
    virtual void Slot0();
    virtual ~Owned_141427AF0();
};

struct Object_141427AF0
{
    const void* pVtbl;            // 0x00
    Owned_141427AF0* pOwned;      // 0x08
    char* pBegin;                 // 0x10
    char* pEnd;                   // 0x18
    char* pCapacity;              // 0x20
};

// 0x0000000141427AF0
Object_141427AF0* sub_0000000141427AF0(Object_141427AF0* pThis, unsigned int nFlags)
{
    if (pThis->pBegin)
    {
        sub_0000000140752EC0(pThis->pBegin, pThis->pCapacity - pThis->pBegin);
        pThis->pBegin = 0;
        pThis->pEnd = 0;
        pThis->pCapacity = 0;
    }
    delete pThis->pOwned;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pThis);
    }
    return pThis;
}
