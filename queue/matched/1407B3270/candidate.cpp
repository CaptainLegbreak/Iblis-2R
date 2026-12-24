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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Owner_1407BC6B0;

// The top bit of the capacity word marks storage the array does not own.
struct Array_1407BC6B0
{
    Owner_1407BC6B0* pData;                        // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_1407BC6B0();   // 0x00000001407BC6B0
};

struct Array;
void sub_00000001407BC480(Array* self); // 0x00000001407BC480

// A growable buffer: freed unless the capacity is negative (storage not owned).
struct Buffer_1407B3270
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10
};

struct Object_1407B3270
{
    char gap00[8];
    Buffer_1407B3270 tName;         // 0x08
    char gap20[0xB8];
    char tEntries0[0x20];           // 0xD8 shared-pointer arrays (0x1407BC480)
    char tEntries1[0x20];           // 0xF8
    char tEntries2[0x20];           // 0x118
    Buffer_1407B3270 tItems;        // 0x138
    char gap150[8];
    Array_1407BC6B0 tOwned;         // 0x158
};

// Scalar deleting destructor: destroys the members in reverse order (the owned objects, the item buffer, the three
// shared-pointer arrays, the name) and frees the object through the default allocator when bit 0 is set.
// 0x00000001407B3270
Object_1407B3270* sub_00000001407B3270(Object_1407B3270* pThis, unsigned int nFlags)
{
    pThis->tOwned.~Array_1407BC6B0();
    if (pThis->tItems.nCapacity >= 0)
    {
        void* pData = pThis->tItems.pData;
        sub_0000000140B3AC60()->Free(pData);
        pThis->tItems.pData = nullptr;
    }
    sub_00000001407BC480(reinterpret_cast<Array*>(pThis->tEntries2));
    sub_00000001407BC480(reinterpret_cast<Array*>(pThis->tEntries1));
    sub_00000001407BC480(reinterpret_cast<Array*>(pThis->tEntries0));
    if (pThis->tName.nCapacity >= 0)
    {
        void* pData = pThis->tName.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThis > (Object_1407B3270*)0)   // LTCG inlined the delete after the pass that drops a decided test
            pAllocator->Free(pThis);
    }
    return pThis;
}
