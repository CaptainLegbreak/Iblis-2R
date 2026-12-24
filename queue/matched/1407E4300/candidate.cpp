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

struct Owner_1409143E0;
void sub_00000001409143E0(Owner_1409143E0* pThis);   // 0x00000001409143E0
struct sub_0000000140919980Strc;
void sub_0000000140919980(sub_0000000140919980Strc* p);   // 0x0000000140919980

// A list of tagged entries, freed through the engine allocator unless the capacity is negative (borrowed storage).
struct EntryList_1407E4300
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
    char unk0x18[0x20];

    __forceinline ~EntryList_1407E4300()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

// A hash map of buffers.
struct Field_00000001407F0EA0
{
    char aData[0x20];                       // 0x00
};
void sub_000000014011F900(Field_00000001407F0EA0* pMap);   // 0x000000014011F900
struct Map_1407E4300 : Field_00000001407F0EA0
{
    __forceinline ~Map_1407E4300() { sub_000000014011F900(this); }
};

// A list of small-buffer objects.
struct Repeated_1402EFD20
{
    char aData[0x18];                       // 0x00
};
void sub_00000001402EFD20(Repeated_1402EFD20* pRepeated);   // 0x00000001402EFD20
struct Slots_1407E4300 : Repeated_1402EFD20
{
    __forceinline ~Slots_1407E4300() { sub_00000001402EFD20(this); }
};

struct RefCount_1407E4300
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
struct SharedRef_1407E4300
{
    void* pObject;                          // 0x00
    RefCount_1407E4300* pCount;             // 0x08

    __forceinline ~SharedRef_1407E4300()
    {
        if (pCount != nullptr)
            pCount->DecRef();
    }
};
struct PooledRef_1407E4300
{
    sub_0000000140919980Strc* p;            // 0x00

    __forceinline ~PooledRef_1407E4300()
    {
        if (p != nullptr)
            sub_0000000140919980(p);
    }
};

struct Owner_1407E4300
{
    void* pUnk00;                           // 0x000
    char unk0x08[0x10];
    PooledRef_1407E4300 tPooled;            // 0x018
    SharedRef_1407E4300 tShared;            // 0x020
    Slots_1407E4300 tSlots;                 // 0x030
    char unk0x48[0xC0];
    EntryList_1407E4300 aLists0;            // 0x108
    EntryList_1407E4300 aLists1;            // 0x140
    EntryList_1407E4300 aLists2;            // 0x178
    EntryList_1407E4300 aLists3;            // 0x1B0
    Map_1407E4300 tMapC;                    // 0x1E8
    Map_1407E4300 tMapD;                    // 0x208
    Map_1407E4300 tMapA;                    // 0x228
    Map_1407E4300 tMapB;                    // 0x248

    // 0x00000001407E4300
    ~Owner_1407E4300();
};

// Clears the container, then destroys its members: the maps, the lists, the slots and the two references.
// 0x00000001407E4300
Owner_1407E4300::~Owner_1407E4300()
{
    sub_00000001409143E0((Owner_1409143E0*)this);
}
