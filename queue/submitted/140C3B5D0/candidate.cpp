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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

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

struct Object_140C3B5D0
{
    char aUnk000[0x118];
    void* pBuffer;                          // 0x118
    char aUnk120[0x08];
    long long nCapacity;                    // 0x128
};

void sub_0000000140C31B00(Object_140C3B5D0* pObject);   // 0x0000000140C31B00

// 0x0000000140C3B5D0
void sub_0000000140C3B5D0(void* pThis, Object_140C3B5D0* pObject)
{
    if (!pObject)
        return;
    if (pObject->nCapacity >= 0)
    {
        void* pBuffer = pObject->pBuffer;
        sub_0000000140BB4BD0()->Free(pBuffer);
        pObject->pBuffer = 0;
    }
    sub_0000000140C31B00(pObject);
    GetAllocator()->Free(pObject);
}
