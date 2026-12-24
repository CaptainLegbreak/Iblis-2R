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

struct Object_1407683D0
{
    void* pFirst;               // 0x00
    void* pSecond;              // 0x08
    void* pThird;               // 0x10
    void* pFourth;              // 0x18
};

// Frees a buffer through the allocator when there is one.
inline void FreeBuffer_1407683D0(void* pBuffer)
{
    if (pBuffer)
        GetAllocator()->Free(pBuffer);
}

// Frees the four buffers the object owns, then the object itself.
// 0x00000001407683D0
Object_1407683D0* sub_00000001407683D0(Object_1407683D0* pObject)
{
    FreeBuffer_1407683D0(pObject->pFirst);
    FreeBuffer_1407683D0(pObject->pSecond);
    FreeBuffer_1407683D0(pObject->pThird);
    FreeBuffer_1407683D0(pObject->pFourth);
    GetAllocator()->Free(pObject);
    return pObject;
}
