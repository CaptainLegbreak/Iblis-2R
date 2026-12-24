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

struct Array_140884D10
{
    void* pData;                           // 0x00
    char _unk0x08[8];
    long long nCapacity;                   // 0x10, negative when the memory is not owned

    ~Array_140884D10()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct sub_000000014011F490
{
    char aData[0x20];

    ~sub_000000014011F490();   // 0x000000014011F490
};

struct Object_140884D10
{
    char _unk0x00[8];
    Array_140884D10 tArray;                // 0x08
    char _unk0x20[0xA0];
    sub_000000014011F490 tMember;               // 0xC0
};

// Destroys the object (the member, then the array when it owns its memory) and frees it when asked.
// 0x0000000140884D10
Object_140884D10* sub_0000000140884D10(Object_140884D10* pObject, unsigned int nFlags)
{
    pObject->~Object_140884D10();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
