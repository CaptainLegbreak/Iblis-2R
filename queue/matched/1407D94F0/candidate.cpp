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

struct Object_1407D94F0
{
    void* pFirst;               // 0x00
    void* pSecond;              // 0x08
    void* pThird;               // 0x10
    void* pFourth;              // 0x18
};

// Frees a buffer through the allocator when there is one.
inline void FreeBuffer_1407D94F0(void* pBuffer)
{
    if (pBuffer)
        GetAllocator()->Free(pBuffer);
}

// Frees the four buffers the object owns, then the object itself.
// 0x00000001407D94F0
Object_1407D94F0* sub_00000001407D94F0(Object_1407D94F0* pObject)
{
    FreeBuffer_1407D94F0(pObject->pFirst);
    FreeBuffer_1407D94F0(pObject->pSecond);
    FreeBuffer_1407D94F0(pObject->pThird);
    FreeBuffer_1407D94F0(pObject->pFourth);
    GetAllocator()->Free(pObject);
    return pObject;
}
