extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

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

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Array_140704110;
void sub_0000000140704110(Array_140704110* pArray);   // 0x0000000140704110
struct Array_0000000140085F80;
void sub_0000000140085F80(Array_0000000140085F80* pArray);   // 0x0000000140085F80
struct Buffer;
void sub_0000000140704180(Buffer* pThis);   // 0x0000000140704180
struct Object_1406DC730;
void sub_00000001406DC730(Object_1406DC730* pThis);   // 0x00000001406DC730

struct Shared_140702070
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int n08;
    long volatile nRefs;                    // 0x0C
};

struct Ref_140702070
{
    Shared_140702070* p;
    ~Ref_140702070()
    {
        Shared_140702070* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            pShared->Destroy();
    }
};

struct SmallString_140702070
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;                    // negative: inline storage
    char aInline[16];

    ~SmallString_140702070()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Base_140702070
{
    char unk000[0x160];
    ~Base_140702070() { sub_00000001406DC730(reinterpret_cast<Object_1406DC730*>(this)); }
};

struct Member220_140702070
{
    char aData[0xC18];
    ~Member220_140702070() { sub_0000000140704180(reinterpret_cast<Buffer*>(this)); }
};

struct MemberE38_140702070
{
    char aData[0x2F8];
    ~MemberE38_140702070() { sub_0000000140085F80(reinterpret_cast<Array_0000000140085F80*>(this)); }
};

struct Member1130_140702070
{
    char aData[0x10];
    ~Member1130_140702070() { sub_0000000140704110(reinterpret_cast<Array_140704110*>(this)); }
};

struct Object_140702070 : Base_140702070
{
    Ref_140702070 tShared;                  // 0x160
    SmallString_140702070 tName;            // 0x168
    char unk190[0x220 - 0x190];
    Member220_140702070 tPanel;             // 0x220
    MemberE38_140702070 tList;              // 0xE38
    Member1130_140702070 tItems;            // 0x1130
};

// Deleting destructor: destroys the members and the base, then frees the object to the global allocator if asked.
// 0x0000000140702070
Object_140702070* sub_0000000140702070(Object_140702070* pThis, unsigned int nFlags)
{
    pThis->~Object_140702070();
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
