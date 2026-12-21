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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Tree_0000000141500A70;
void sub_0000000141500A70(Tree_0000000141500A70* pTree);   // 0x0000000141500A70

// A buffer whose capacity is negative when it doesn't own its storage.
struct Buffer_141501100
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};

inline void DestroyBuffer_141501100(Buffer_141501100* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Object_141501100
{
    char pad00[0x10];
    Buffer_141501100 tFirst;                // 0x10
    char pad28[0x10];
    Buffer_141501100 tSecond;               // 0x38
    char pad50[0x18];
    char aTree[0x10];                       // 0x68 (destroyed by 141500A70)
};

// Scalar deleting destructor: destroys the tree at 0x68 and both buffers, then frees the object when asked.
// 0x0000000141501100
Object_141501100* sub_0000000141501100(Object_141501100* pThis, unsigned int nFlags)
{
    sub_0000000141500A70((Tree_0000000141500A70*)pThis->aTree);
    DestroyBuffer_141501100(&pThis->tSecond);
    DestroyBuffer_141501100(&pThis->tFirst);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThis)
            pAllocator->Free(pThis);
    }
    return pThis;
}
