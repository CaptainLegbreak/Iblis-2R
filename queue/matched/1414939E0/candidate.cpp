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

struct Element_1406B4820
{
    virtual void Destroy(unsigned int nFlags);
};

struct Array_1406B4820
{
    Element_1406B4820** ppData;             // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
};
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

extern const char g_00000001417346D8[];   // 0x00000001417346D8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Message_141493A80
{
    void SharedDtor();   // 0x0000000141493A80
    const void* pVtbl;                      // 0x00
    void* pBuffer;                          // 0x08
    char _unk0x10[8];
    long long nCapacity;                    // 0x18, negative when the buffer is not owned
    char _unk0x20[0x58];
    Array_1406B4820 tChildren;              // 0x78
};


// Scalar deleting destructor: releases the children and the owned buffer, then frees the object when asked.
// 0x00000001414939E0
Message_141493A80* sub_00000001414939E0(Message_141493A80* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417346D8;
    pObject->SharedDtor();
    sub_00000001406B4820(&pObject->tChildren);
    if (pObject->nCapacity >= 0)
    {
        void* pBuffer = pObject->pBuffer;
        sub_0000000140B3AC60()->Free(pBuffer);
    }
    pObject->pVtbl = g_000000014167F0C8;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        pAllocator->Free(pObject);
    }
    return pObject;
}
