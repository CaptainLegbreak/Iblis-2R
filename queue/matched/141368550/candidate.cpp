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

extern const char g_0000000141718768[];   // 0x0000000141718768
struct Array_14005CC30;
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30

// A buffer whose capacity is negative when it doesn't own its storage.
struct Buffer_141368550
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};

inline void DestroyBuffer_141368550(Buffer_141368550* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Object_141368550
{
    const void* pVtbl;                      // 0x00
    Buffer_141368550 tFirst;                // 0x08
    char pad20[0x10];
    Buffer_141368550 tSecond;               // 0x30
    char pad48[0x10];
    char aArray[0x18];                      // 0x58 (destroyed by 14005CC30)
};

// Scalar deleting destructor: destroys the array at 0x58 and both buffers, falls back to the base class's vtable
// and frees the object when asked.
// 0x0000000141368550
Object_141368550* sub_0000000141368550(Object_141368550* pThis, unsigned int nFlags)
{
    sub_000000014005CC30((Array_14005CC30*)pThis->aArray);
    DestroyBuffer_141368550(&pThis->tSecond);
    DestroyBuffer_141368550(&pThis->tFirst);
    pThis->pVtbl = g_0000000141718768;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
