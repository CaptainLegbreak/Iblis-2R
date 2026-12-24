// Ported by tools/clone_port.py from the verified 0x00000001414939E0 (sub_00000001414939E0): the same code once relocations are masked.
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

struct Element_1406D70E0
{
    virtual void Destroy(unsigned int nFlags);
};

struct Array_1406D70E0
{
    Element_1406D70E0** ppData;             // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
    ~Array_1406D70E0();                     // 0x00000001406D70E0
};

extern const char g_0000000141733D48[];   // 0x0000000141733D48
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Message_1414838A0
{
    void SharedDtor();   // 0x00000001414838A0
    const void* pVtbl;                      // 0x00
    void* pBuffer;                          // 0x08
    char _unk0x10[8];
    long long nCapacity;                    // 0x18, negative when the buffer is not owned
    char _unk0x20[0x58];
    Array_1406D70E0 tChildren;              // 0x78
};


// Scalar deleting destructor: releases the children and the owned buffer, then frees the object when asked.
// 0x0000000141483800
Message_1414838A0* sub_0000000141483800(Message_1414838A0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141733D48;
    pObject->SharedDtor();
    pObject->tChildren.~Array_1406D70E0();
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
