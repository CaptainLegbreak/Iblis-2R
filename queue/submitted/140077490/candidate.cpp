struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct D2BucketTable;
struct Array_140078340;
struct Object_140077640;
struct Array_0000000140077F00;
struct List_1400782B0;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
void sub_0000000140078340(Array_140078340* pThis);   // 0x0000000140078340
void sub_0000000140077640(Object_140077640* pThis);   // 0x0000000140077640
void sub_0000000140077F00(Array_0000000140077F00* pArray);   // 0x0000000140077F00
void sub_00000001400782B0(List_1400782B0* pList);   // 0x00000001400782B0

// A buffer whose capacity is negative while its storage is not owned.
struct Buffer_140077490
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    ~Buffer_140077490()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Table_140077490
{
    char aData[0x20];
    ~Table_140077490() { Member_14006EFD0((D2BucketTable*)this); }
};
struct Objects_140077490
{
    char aData[0x11AA4];
    ~Objects_140077490() { sub_0000000140078340((Array_140078340*)this); }
};
struct Flag_140077490
{
    bool bSet;                              // 0x00
    ~Flag_140077490() { bSet = false; }
};
struct Entries_140077490
{
    char aData[8];
    ~Entries_140077490() { sub_0000000140077640((Object_140077640*)this); }
};
struct Array_140077490
{
    char aData[8];
    ~Array_140077490() { sub_0000000140077F00((Array_0000000140077F00*)this); }
};
struct List_140077490
{
    char aData[8];
    ~List_140077490() { sub_00000001400782B0((List_1400782B0*)this); }
};

struct Deletable_140077490
{
    virtual void Destroy(int nFlags);
};

struct Owned_140077490
{
    Deletable_140077490* pObject;           // 0x00
    ~Owned_140077490()
    {
        if (pObject)
            pObject->Destroy(1);
    }
};

struct Value_140076B60
{
    char pad0[0x190];
    Buffer_140077490 tFirst;                // 0x190
    char pad1A8[0x1B0 - 0x1A8];
    Buffer_140077490 tSecond;               // 0x1B0
    char pad1C8[0x3838 - 0x1C8];
    Array_140077490 tArray;                 // 0x3838
    char pad3840[0x5808 - 0x3840];
    List_140077490 tList;                   // 0x5808
    char pad5810[0x5820 - 0x5810];
    Buffer_140077490 tThird;                // 0x5820
    char pad5838[0x5BA8 - 0x5838];
    Objects_140077490 tObjects;             // 0x5BA8
    Flag_140077490 tFlag;                   // 0x1764C
    char pad1764D[0x17680 - 0x1764D];
    Entries_140077490 tEntries;             // 0x17680
    char pad17688[0x17958 - 0x17688];
    Buffer_140077490 tFourth;               // 0x17958
    char pad17970[0x17AB0 - 0x17970];
    Buffer_140077490 tFifth;                // 0x17AB0
    char pad17AC8[0x17AD0 - 0x17AC8];
    Buffer_140077490 tSixth;                // 0x17AD0
    Buffer_140077490 tSeventh;              // 0x17AE8
    char pad17B00[0x17B08 - 0x17B00];
    Owned_140077490 tOwned;                 // 0x17B08
    Table_140077490 tFirstTable;            // 0x17B10
    Table_140077490 tSecondTable;           // 0x17B30

    ~Value_140076B60();
};

// 0x0000000140077490
Value_140076B60::~Value_140076B60()
// iblis: differs the destructor; the caller's declaration names it as a function taking the object
{
}
