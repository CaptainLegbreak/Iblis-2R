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

struct Array_14086C7A0
{
    void* pData;                           // 0x00
    char _unk0x08[8];
    long long nCapacity;                   // 0x10, negative when the memory is not owned

    ~Array_14086C7A0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Member_140876640
{
    char aData[0x20];

    ~Member_140876640();   // 0x0000000140876640
};

struct Object_14086C7A0
{
    char _unk0x00[8];
    Array_14086C7A0 tArray;                // 0x08
    char _unk0x20[0xB8];
    Member_140876640 tFirst;               // 0xD8
    Member_140876640 tSecond;              // 0xF8
};

// Destroys the object (both members, then the array when it owns its memory) and frees it when asked.
// 0x000000014086C7A0
Object_14086C7A0* sub_000000014086C7A0(Object_14086C7A0* pObject, unsigned int nFlags)
{
    pObject->~Object_14086C7A0();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
