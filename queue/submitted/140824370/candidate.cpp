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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Owner_14082D7F0;

// The top bit of the capacity word marks storage the array does not own.
struct Array_14082D7F0
{
    Owner_14082D7F0* pData;                        // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_14082D7F0();   // 0x000000014082D7F0
};

struct Array;
void sub_000000014082D5C0(Array* self); // 0x000000014082D5C0

// A growable buffer: freed unless the capacity is negative (storage not owned).
struct Buffer_140824370
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10
};

struct Object_140824370
{
    char gap00[8];
    Buffer_140824370 tName;         // 0x08
    char gap20[0xB8];
    char tEntries0[0x20];           // 0xD8 shared-pointer arrays (0x14082D5C0)
    char tEntries1[0x20];           // 0xF8
    char tEntries2[0x20];           // 0x118
    Buffer_140824370 tItems;        // 0x138
    char gap150[8];
    Array_14082D7F0 tOwned;         // 0x158
};

// Scalar deleting destructor: destroys the members in reverse order (the owned objects, the item buffer, the three
// shared-pointer arrays, the name) and frees the object through the default allocator when bit 0 is set.
// 0x0000000140824370
Object_140824370* sub_0000000140824370(Object_140824370* pThis, unsigned int nFlags)
{
    pThis->tOwned.~Array_14082D7F0();
    if (pThis->tItems.nCapacity >= 0)
    {
        void* pData = pThis->tItems.pData;
        sub_0000000140BB4BD0()->Free(pData);
        pThis->tItems.pData = nullptr;
    }
    sub_000000014082D5C0(reinterpret_cast<Array*>(pThis->tEntries2));
    sub_000000014082D5C0(reinterpret_cast<Array*>(pThis->tEntries1));
    sub_000000014082D5C0(reinterpret_cast<Array*>(pThis->tEntries0));
    if (pThis->tName.nCapacity >= 0)
    {
        void* pData = pThis->tName.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThis > (Object_140824370*)0)   // LTCG inlined the delete after the pass that drops a decided test
            pAllocator->Free(pThis);
    }
    return pThis;
}
