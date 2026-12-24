// Deletes an object: frees its owned buffer, runs its teardown, then returns its memory to the default allocator.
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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_140BB6B90
{
    char aUnk000[0x118];
    void* pBuffer;                          // 0x118
    char aUnk120[0x08];
    long long nCapacity;                    // 0x128
};

void sub_0000000140BB6B90(Object_140BB6B90* pThis);   // 0x0000000140BB6B90

// 0x0000000140BC05A0
void sub_0000000140BC05A0(void* pThis, Object_140BB6B90* pObject)
{
    if (!pObject)
        return;
    if (pObject->nCapacity >= 0)
    {
        void* pBuffer = pObject->pBuffer;
        sub_0000000140B3AC60()->Free(pBuffer);
        pObject->pBuffer = 0;
    }
    sub_0000000140BB6B90(pObject);
    GetAllocator()->Free(pObject);
}
