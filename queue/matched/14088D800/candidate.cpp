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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct sub_000000014088DB60_Owner;
void sub_000000014088DB60(sub_000000014088DB60_Owner* pThis);   // 0x000000014088DB60
struct sub_000000014088DBA0_Array;
void sub_000000014088DBA0(sub_000000014088DBA0_Array* pArray);   // 0x000000014088DBA0
struct Entry_14088E030;
void sub_000000014088E030(Entry_14088E030* pFirst, Entry_14088E030* pLast);   // 0x000000014088E030

struct Small_14088D800
{
    char a[0x18];
    ~Small_14088D800() { sub_000000014088DBA0((sub_000000014088DBA0_Array*)this); }
};

struct Owner_14088D800
{
    char a[0x48];
    ~Owner_14088D800() { sub_000000014088DB60((sub_000000014088DB60_Owner*)this); }
};

// An owned array of 0xD0-byte entries; capacity negative when the storage is not owned.
struct Entries_14088D800
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~Entries_14088D800()
    {
        sub_000000014088E030((Entry_14088E030*)pData, (Entry_14088E030*)(pData + nSize * 0xD0));
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = nullptr;
        }
    }
};

struct Buffer_14088D800
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~Buffer_14088D800()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Object_14088D800
{
    char a00[8];
    Small_14088D800 aSmall[3];              // 0x08
    Owner_14088D800 aOwners[3];             // 0x50
    Entries_14088D800 tEntries;             // 0x128
    char a140[0x188 - 0x140];
    Buffer_14088D800 tFirst;                // 0x188
    char a1A0[0x248 - 0x1A0];
    Buffer_14088D800 tSecond;               // 0x248
};

struct Ptr_14088D800
{
    Object_14088D800* p;
};

// The owning pointer's deleter: destroys the object and frees it through the default allocator.
// 0x000000014088D800
void sub_000000014088D800(Ptr_14088D800* pPtr)
{
    if (Object_14088D800* pObject = pPtr->p)
    {
        pObject->~Object_14088D800();
        GetAllocator()->Free(pObject);
    }
}
