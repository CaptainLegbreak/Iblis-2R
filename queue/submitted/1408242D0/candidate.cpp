struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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

extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Array_1408242D0
{
    void* pData;                           // 0x00
    char _unk0x08[8];
    long long nCapacity;                   // 0x10, negative when the memory is not owned

    ~Array_1408242D0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct sub_000000014097E700
{
    char aData[0x20];

    ~sub_000000014097E700();   // 0x000000014097E700
};

struct Object_1408242D0
{
    char _unk0x00[8];
    Array_1408242D0 tArray;                // 0x08
    char _unk0x20[0xB0];
    sub_000000014097E700 tMember;               // 0xD0
};

// Destroys the object (the member, then the array when it owns its memory) and frees it when asked.
// 0x00000001408242D0
Object_1408242D0* sub_00000001408242D0(Object_1408242D0* pObject, unsigned int nFlags)
{
    pObject->~Object_1408242D0();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
