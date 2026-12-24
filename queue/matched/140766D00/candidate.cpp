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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Array_1401F0DC0;
void sub_00000001401F0DC0(Array_1401F0DC0* pArray);   // 0x00000001401F0DC0

struct Buffer_140766D00
{
    void* pData;                  // 0x00
    long long nCount;             // 0x08
    long long nCapacity;          // 0x10 (negative when the storage is not owned)

    ~Buffer_140766D00()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_140766D00
{
    Buffer_140766D00 tFirst;      // 0x00
    char unk0x18[0x40];
    Buffer_140766D00 tSecond;     // 0x58
    char unk0x70[0x40];
    Buffer_140766D00 tThird;      // 0xB0
    char unk0xC8[0x20];
    char aE8[0x28];               // 0xE8

    ~Object_140766D00()
    {
        sub_00000001401F0DC0(reinterpret_cast<Array_1401F0DC0*>(aE8));
    }
};

struct Owner_140766D00
{
    Object_140766D00* pObject;    // 0x00
};

// Deletes the owned object (a unique pointer's reset): its members are torn down, then it goes back to the
// default allocator.
// 0x0000000140766D00
void sub_0000000140766D00(Owner_140766D00* pOwner)
{
    Object_140766D00* pObject = pOwner->pObject;
    if (pObject)
    {
        pObject->~Object_140766D00();
        GetAllocator()->Free(pObject);
    }
}
