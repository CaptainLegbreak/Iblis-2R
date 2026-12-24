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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Buffer_140C72150
{
    void* pData;                  // 0x00
    long long nCount;             // 0x08
    long long nCapacity;          // 0x10 (negative when the storage is not owned)

    ~Buffer_140C72150()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_140C721E0;
void sub_0000000140C721E0(void* pUnused, Object_140C721E0* pObject);   // 0x0000000140C721E0

struct Object_140C72150
{
    char unk0x00[0x10];
    Object_140C721E0* pOwned;               // 0x10
    char unk0x18[0x08];
    Buffer_140C72150 tBuffer;     // 0x20
};

// Scalar deleting destructor (compiler-made in the original): releases the buffer, then frees the object when asked to.
// 0x0000000140C72150
Object_140C72150* sub_0000000140C72150(Object_140C72150* pThis, unsigned int nFlags)
{
    pThis->tBuffer.~Buffer_140C72150();
    if (pThis->pOwned)
        sub_0000000140C721E0(nullptr, pThis->pOwned);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThis)
            pAllocator->Free(pThis);
    }
    return pThis;
}
