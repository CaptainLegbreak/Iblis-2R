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

struct Owner_140986F80;
void sub_0000000140986F80(Owner_140986F80* pThis);   // 0x0000000140986F80
struct sub_000000014098C520Strc;
void sub_000000014098C520(sub_000000014098C520Strc* p);   // 0x000000014098C520

// A list of tagged entries, freed through the engine allocator unless the capacity is negative (borrowed storage).
struct EntryList_1408554B0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
    char unk0x18[0x20];

    __forceinline ~EntryList_1408554B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

// A hash map of buffers.
struct Field_00000001408620E0
{
    char aData[0x20];                       // 0x00
};
void sub_0000000140145450(Field_00000001408620E0* pMap);   // 0x0000000140145450
struct Map_1408554B0 : Field_00000001408620E0
{
    __forceinline ~Map_1408554B0() { sub_0000000140145450(this); }
};

// A list of small-buffer objects.
struct Repeated_14033A970
{
    char aData[0x18];                       // 0x00
};
void sub_000000014033A970(Repeated_14033A970* pRepeated);   // 0x000000014033A970
struct Slots_1408554B0 : Repeated_14033A970
{
    __forceinline ~Slots_1408554B0() { sub_000000014033A970(this); }
};

struct RefCount_1408554B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    __forceinline void DecWeak()
    {
        long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }
    __forceinline void DecRef()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            DecWeak();
        }
    }
};
struct SharedRef_1408554B0
{
    void* pObject;                          // 0x00
    RefCount_1408554B0* pCount;             // 0x08

    __forceinline ~SharedRef_1408554B0()
    {
        if (pCount != nullptr)
            pCount->DecRef();
    }
};
struct PooledRef_1408554B0
{
    sub_000000014098C520Strc* p;            // 0x00

    __forceinline ~PooledRef_1408554B0()
    {
        if (p != nullptr)
            sub_000000014098C520(p);
    }
};

struct Owner_1408554B0
{
    void* pUnk00;                           // 0x000
    char unk0x08[0x10];
    PooledRef_1408554B0 tPooled;            // 0x018
    SharedRef_1408554B0 tShared;            // 0x020
    Slots_1408554B0 tSlots;                 // 0x030
    char unk0x48[0xC0];
    EntryList_1408554B0 aLists0;            // 0x108
    EntryList_1408554B0 aLists1;            // 0x140
    EntryList_1408554B0 aLists2;            // 0x178
    EntryList_1408554B0 aLists3;            // 0x1B0
    Map_1408554B0 tMapC;                    // 0x1E8
    Map_1408554B0 tMapD;                    // 0x208
    Map_1408554B0 tMapA;                    // 0x228
    Map_1408554B0 tMapB;                    // 0x248

    // 0x00000001408554B0
    ~Owner_1408554B0();
};

// Clears the container, then destroys its members: the maps, the lists, the slots and the two references.
// 0x00000001408554B0
Owner_1408554B0::~Owner_1408554B0()
{
    sub_0000000140986F80((Owner_140986F80*)this);
}
