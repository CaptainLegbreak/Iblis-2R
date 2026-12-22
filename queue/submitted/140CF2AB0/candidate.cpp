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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Buffer_140CF2AB0
{
    void* pData;                  // 0x00
    long long nCount;             // 0x08
    long long nCapacity;          // 0x10 (negative when the storage is not owned)

    ~Buffer_140CF2AB0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_140CF2B40;
void sub_0000000140CF2B40(void* pUnused, Object_140CF2B40* pObject);   // 0x0000000140CF2B40

struct Object_140CF2AB0
{
    char unk0x00[0x10];
    Object_140CF2B40* pOwned;               // 0x10
    char unk0x18[0x08];
    Buffer_140CF2AB0 tBuffer;     // 0x20
};

// Scalar deleting destructor (compiler-made in the original): releases the buffer, then frees the object when asked to.
// 0x0000000140CF2AB0
Object_140CF2AB0* sub_0000000140CF2AB0(Object_140CF2AB0* pThis, unsigned int nFlags)
{
    pThis->tBuffer.~Buffer_140CF2AB0();
    if (pThis->pOwned)
        sub_0000000140CF2B40(nullptr, pThis->pOwned);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThis)
            pAllocator->Free(pThis);
    }
    return pThis;
}
