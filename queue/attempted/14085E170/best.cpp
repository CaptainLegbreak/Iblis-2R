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

struct Table_14088A990;
void sub_000000014088A990(Table_14088A990* pThis);   // 0x000000014088A990
struct Map_14088AA40;
void sub_000000014088AA40(Map_14088AA40* pMap);   // 0x000000014088AA40
struct SharedPtr_140167830;
void sub_00000001401AE0F0(SharedPtr_140167830* pShared);   // 0x00000001401AE0F0
struct Element_14053CBF0
{
    char aData[0x20];
};
void sub_000000014053CBF0(Element_14053CBF0* pFirst, Element_14053CBF0* pLast);   // 0x000000014053CBF0

struct RefCount_14085E170
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

// An array of 0x20-byte elements; a negative capacity marks storage it does not own.
struct Array_14085E170
{
    Element_14053CBF0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~Array_14085E170()
    {
        sub_000000014053CBF0(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            Element_14053CBF0* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Shared_14085E170
{
    void* pObject;                          // 0x00
    RefCount_14085E170* pRefCount;          // 0x08

    ~Shared_14085E170()
    {
        RefCount_14085E170* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct SharedSlot_14085E170
{
    void* pObject;                          // 0x00
    void* pRefCount;                        // 0x08

    ~SharedSlot_14085E170()
    {
        sub_00000001401AE0F0(reinterpret_cast<SharedPtr_140167830*>(this));
    }
};

struct MapMember_14085E170
{
    char aData[0x20];

    ~MapMember_14085E170()
    {
        sub_000000014088AA40(reinterpret_cast<Map_14088AA40*>(this));
    }
};

struct TableMember_14085E170
{
    char aData[0x10];

    ~TableMember_14085E170()
    {
        sub_000000014088A990(reinterpret_cast<Table_14088A990*>(this));
    }
};

struct Object_14085E170
{
    Array_14085E170 tElements;              // 0x00
    char unk0x18[0xE0 - 0x18];
    SharedSlot_14085E170 aShared[6];        // 0xE0
    Shared_14085E170 tShared;               // 0x140
    MapMember_14085E170 tMap;               // 0x150
    TableMember_14085E170 tTable;           // 0x170

    ~Object_14085E170();
};

// Destroys the members in reverse order: the table, the map, the shared pointer, the six shared slots and the
// element array.
// 0x000000014085E170
Object_14085E170::~Object_14085E170()
{
}
