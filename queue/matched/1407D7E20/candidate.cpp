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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Array_140235B10;
void sub_0000000140235B10(Array_140235B10* pArray);   // 0x0000000140235B10

struct Buffer_1407D7E20
{
    void* pData;                  // 0x00
    long long nCount;             // 0x08
    long long nCapacity;          // 0x10 (negative when the storage is not owned)

    ~Buffer_1407D7E20()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1407D7E20
{
    Buffer_1407D7E20 tFirst;      // 0x00
    char unk0x18[0x40];
    Buffer_1407D7E20 tSecond;     // 0x58
    char unk0x70[0x40];
    Buffer_1407D7E20 tThird;      // 0xB0
    char unk0xC8[0x20];
    char aE8[0x28];               // 0xE8

    ~Object_1407D7E20()
    {
        sub_0000000140235B10(reinterpret_cast<Array_140235B10*>(aE8));
    }
};

struct Owner_1407D7E20
{
    Object_1407D7E20* pObject;    // 0x00
};

// Deletes the owned object (a unique pointer's reset): its members are torn down, then it goes back to the
// default allocator.
// 0x00000001407D7E20
void sub_00000001407D7E20(Owner_1407D7E20* pOwner)
{
    Object_1407D7E20* pObject = pOwner->pObject;
    if (pObject)
    {
        pObject->~Object_1407D7E20();
        GetAllocator()->Free(pObject);
    }
}
