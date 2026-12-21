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

extern const char g_00000001417743D0[];   // 0x00000001417743D0

// A buffer whose capacity is negative when it doesn't own its storage.
struct Buffer_141373520
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};

inline void DestroyBuffer_141373520(Buffer_141373520* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Object_141373520
{
    const void* pVtbl;                      // 0x00
    Buffer_141373520 tFirst;                // 0x08
    char pad20[0x10];
    Buffer_141373520 tSecond;               // 0x30
};

// Scalar deleting destructor: frees both buffers, falls back to the base class's vtable and frees the object
// when asked.
// 0x0000000141373520
Object_141373520* sub_0000000141373520(Object_141373520* pThis, unsigned int nFlags)
{
    DestroyBuffer_141373520(&pThis->tSecond);
    DestroyBuffer_141373520(&pThis->tFirst);
    pThis->pVtbl = g_00000001417743D0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
