// Scalar deleting destructor: frees the owned buffer at 0x10, falls back to the base vtable, then frees the object through the default allocator when bit 0 of the flags is set.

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
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60


extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern const char g_00000001416CFEE8[];   // 0x00000001416CFEE8
extern const char g_0000000141645A60[];   // 0x0000000141645A60

struct Buffer_141064D80
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: storage not owned

    ~Buffer_141064D80()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Object_141064D80
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10 - 0x08];
    Buffer_141064D80 tBuffer;               // 0x10
};

// 0x0000000141064D80
Object_141064D80* sub_0000000141064D80(Object_141064D80* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001416CFEE8;
    pObject->tBuffer.~Buffer_141064D80();
    pObject->pVtbl = g_0000000141645A60;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_pAllocator;
        if (!pAllocator)
        {
            g_DefaultAllocator.pVtbl = g_000000014169B820;
            pAllocator = (IAllocator*)&g_DefaultAllocator;
            g_pAllocator = pAllocator;
        }
        pAllocator->Free(pObject);
    }
    return pObject;
}
