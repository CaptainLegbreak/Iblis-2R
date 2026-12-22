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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_00000001408FF100_Owner;
void sub_00000001408FF100(sub_00000001408FF100_Owner* pThis);   // 0x00000001408FF100
struct sub_00000001408FF140_Array;
void sub_00000001408FF140(sub_00000001408FF140_Array* pArray);   // 0x00000001408FF140
struct Entry_1408FF5D0;
void sub_00000001408FF5D0(Entry_1408FF5D0* pFirst, Entry_1408FF5D0* pLast);   // 0x00000001408FF5D0

struct Small_1408FEDA0
{
    char a[0x18];
    ~Small_1408FEDA0() { sub_00000001408FF140((sub_00000001408FF140_Array*)this); }
};

struct Owner_1408FEDA0
{
    char a[0x48];
    ~Owner_1408FEDA0() { sub_00000001408FF100((sub_00000001408FF100_Owner*)this); }
};

// An owned array of 0xD0-byte entries; capacity negative when the storage is not owned.
struct Entries_1408FEDA0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~Entries_1408FEDA0()
    {
        sub_00000001408FF5D0((Entry_1408FF5D0*)pData, (Entry_1408FF5D0*)(pData + nSize * 0xD0));
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = nullptr;
        }
    }
};

struct Buffer_1408FEDA0
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~Buffer_1408FEDA0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Object_1408FEDA0
{
    char a00[8];
    Small_1408FEDA0 aSmall[3];              // 0x08
    Owner_1408FEDA0 aOwners[3];             // 0x50
    Entries_1408FEDA0 tEntries;             // 0x128
    char a140[0x188 - 0x140];
    Buffer_1408FEDA0 tFirst;                // 0x188
    char a1A0[0x248 - 0x1A0];
    Buffer_1408FEDA0 tSecond;               // 0x248
};

struct Ptr_1408FEDA0
{
    Object_1408FEDA0* p;
};

// The owning pointer's deleter: destroys the object and frees it through the default allocator.
// 0x00000001408FEDA0
void sub_00000001408FEDA0(Ptr_1408FEDA0* pPtr)
{
    if (Object_1408FEDA0* pObject = pPtr->p)
    {
        pObject->~Object_1408FEDA0();
        GetAllocator()->Free(pObject);
    }
}
