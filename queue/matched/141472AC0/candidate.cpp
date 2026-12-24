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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Tree_0000000141472430;
void sub_0000000141472430(Tree_0000000141472430* pTree);   // 0x0000000141472430

// A buffer whose capacity is negative when it doesn't own its storage.
struct Buffer_141472AC0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};

inline void DestroyBuffer_141472AC0(Buffer_141472AC0* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

struct Object_141472AC0
{
    char pad00[0x10];
    Buffer_141472AC0 tFirst;                // 0x10
    char pad28[0x10];
    Buffer_141472AC0 tSecond;               // 0x38
    char pad50[0x18];
    char aTree[0x10];                       // 0x68 (destroyed by 141472430)
};

// Scalar deleting destructor: destroys the tree at 0x68 and both buffers, then frees the object when asked.
// 0x0000000141472AC0
Object_141472AC0* sub_0000000141472AC0(Object_141472AC0* pThis, unsigned int nFlags)
{
    sub_0000000141472430((Tree_0000000141472430*)pThis->aTree);
    DestroyBuffer_141472AC0(&pThis->tSecond);
    DestroyBuffer_141472AC0(&pThis->tFirst);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThis)
            pAllocator->Free(pThis);
    }
    return pThis;
}
