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

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Array_1406944C0;
void sub_00000001406944C0(Array_1406944C0* pArray);   // 0x00000001406944C0
struct Array_0000000140077270;
void sub_0000000140077270(Array_0000000140077270* pArray);   // 0x0000000140077270
struct Buffer;
void sub_0000000140694530(Buffer* pThis);   // 0x0000000140694530
struct Object_14066CB00;
void sub_000000014066CB00(Object_14066CB00* pThis);   // 0x000000014066CB00

struct Shared_140692440
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int n08;
    long volatile nRefs;                    // 0x0C
};

struct Ref_140692440
{
    Shared_140692440* p;
    ~Ref_140692440()
    {
        Shared_140692440* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            pShared->Destroy();
    }
};

struct SmallString_140692440
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;                    // negative: inline storage
    char aInline[16];

    ~SmallString_140692440()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Base_140692440
{
    char unk000[0x160];
    ~Base_140692440() { sub_000000014066CB00(reinterpret_cast<Object_14066CB00*>(this)); }
};

struct Member220_140692440
{
    char aData[0xC18];
    ~Member220_140692440() { sub_0000000140694530(reinterpret_cast<Buffer*>(this)); }
};

struct MemberE38_140692440
{
    char aData[0x2F8];
    ~MemberE38_140692440() { sub_0000000140077270(reinterpret_cast<Array_0000000140077270*>(this)); }
};

struct Member1130_140692440
{
    char aData[0x10];
    ~Member1130_140692440() { sub_00000001406944C0(reinterpret_cast<Array_1406944C0*>(this)); }
};

struct Object_140692440 : Base_140692440
{
    Ref_140692440 tShared;                  // 0x160
    SmallString_140692440 tName;            // 0x168
    char unk190[0x220 - 0x190];
    Member220_140692440 tPanel;             // 0x220
    MemberE38_140692440 tList;              // 0xE38
    Member1130_140692440 tItems;            // 0x1130
};

// Deleting destructor: destroys the members and the base, then frees the object to the global allocator if asked.
// 0x0000000140692440
Object_140692440* sub_0000000140692440(Object_140692440* pThis, unsigned int nFlags)
{
    pThis->~Object_140692440();
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
