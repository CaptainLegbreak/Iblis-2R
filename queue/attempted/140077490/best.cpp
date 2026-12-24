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
struct Object_140078340;
struct Object_140077640;
struct sub_0000000140B3AC60_Pair;
struct Array_0000000140077F00;
struct List_1400782B0;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
void sub_0000000140078340(Object_140078340* pThis);   // 0x0000000140078340
void sub_0000000140077640(Object_140077640* pThis);   // 0x0000000140077640
void sub_0000000140B3AC60(sub_0000000140B3AC60_Pair* pThis);   // 0x0000000140B3AC60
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
    char aData[8];
    ~Objects_140077490() { sub_0000000140078340((Object_140078340*)this); }
};
struct Entries_140077490
{
    char aData[8];
    ~Entries_140077490() { sub_0000000140077640((Object_140077640*)this); }
};
struct Pair_140077490
{
    char aData[8];
    ~Pair_140077490() { sub_0000000140B3AC60((sub_0000000140B3AC60_Pair*)this); }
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
    Objects_140077490 tObjects;             // 0x5820
    char pad5828[0x18F90 - 0x5828];
    Entries_140077490 tEntries;             // 0x18F90
    char pad18F98[0x19268 - 0x18F98];
    Buffer_140077490 tThird;                // 0x19268
    char pad19280[0x193C0 - 0x19280];
    Pair_140077490 tPair;                   // 0x193C0
    char pad193C8[0x193F8 - 0x193C8];
    Buffer_140077490 tFourth;               // 0x193F8
    Buffer_140077490 tFifth;                // 0x19410
    char pad19428[0x19430 - 0x19428];
    Owned_140077490 tOwned;                 // 0x19430
    Table_140077490 tFirstTable;            // 0x19438
    Table_140077490 tSecondTable;           // 0x19458

    ~Value_140076B60();
};

// 0x0000000140077490
Value_140076B60::~Value_140076B60()
// iblis: differs the destructor; the caller's declaration names it as a function taking the object
{
}
