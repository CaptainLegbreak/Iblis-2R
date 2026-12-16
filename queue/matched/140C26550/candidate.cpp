// A deleter: destroys the object in place (base vtable, then its owned buffer at +0x48 and its tagged slot at +0x18) and gives its memory
// back to the default allocator.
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

struct TaggedSlot14008DC40
{
    unsigned long long nValue;
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_140C26550
{
    void* pData;                        // 0x00
    char unk0x08[0x08];                 // 0x08
    long long nCapacity;                // 0x10
};

inline void FreeBuffer_140C26550(Buffer_140C26550* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pData = pBuffer->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}

struct Object140C26550
{
    const void* pVtbl;                  // 0x00
    char unk0x08[0x10];                 // 0x08
    TaggedSlot14008DC40 tSlot;          // 0x18
    char unk0x20[0x30];                 // 0x20
    Buffer_140C26550 tBuffer;           // 0x50
};

extern const char g_0000000141736560[];   // 0x0000000141736560
void sub_000000014008DC40(TaggedSlot14008DC40* pSlot);   // 0x000000014008DC40

// 0x0000000140C26550
void sub_0000000140C26550(void* pThis, Object140C26550* pObject)
{
    if (pObject)
    {
        pObject->pVtbl = g_0000000141736560;
        FreeBuffer_140C26550(&pObject->tBuffer);
        sub_000000014008DC40(&pObject->tSlot);
        GetAllocator()->Free(pObject);
    }
}
