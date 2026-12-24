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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern const char g_000000014162BF30[];   // 0x000000014162BF30
struct Array_14005CC40;
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40

// A buffer whose capacity is negative when it doesn't own its storage.
struct Buffer_1412D9930
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};

inline void DestroyBuffer_1412D9930(Buffer_1412D9930* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

struct Object_1412D9930
{
    const void* pVtbl;                      // 0x00
    Buffer_1412D9930 tFirst;                // 0x08
    char pad20[0x10];
    Buffer_1412D9930 tSecond;               // 0x30
    char pad48[0x10];
    char aArray[0x18];                      // 0x58 (destroyed by 14005CC40)
};

// Scalar deleting destructor: destroys the array at 0x58 and both buffers, falls back to the base class's vtable
// and frees the object when asked.
// 0x00000001412D9930
Object_1412D9930* sub_00000001412D9930(Object_1412D9930* pThis, unsigned int nFlags)
{
    sub_000000014005CC40((Array_14005CC40*)pThis->aArray);
    DestroyBuffer_1412D9930(&pThis->tSecond);
    DestroyBuffer_1412D9930(&pThis->tFirst);
    pThis->pVtbl = g_000000014162BF30;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
