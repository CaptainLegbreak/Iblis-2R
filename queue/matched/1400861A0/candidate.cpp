struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct D2BucketTable;
struct Object_140086300;
struct Object_1400863A0;
struct sub_0000000140086410_Pair;
struct Array_0000000140086CC0;
struct List_140087070;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
void sub_0000000140086300(Object_140086300* pThis);   // 0x0000000140086300
void sub_00000001400863A0(Object_1400863A0* pThis);   // 0x00000001400863A0
void sub_0000000140086410(sub_0000000140086410_Pair* pThis);   // 0x0000000140086410
void sub_0000000140086CC0(Array_0000000140086CC0* pArray);   // 0x0000000140086CC0
void sub_0000000140087070(List_140087070* pList);   // 0x0000000140087070

// A buffer whose capacity is negative while its storage is not owned.
struct Buffer_1400861A0
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    ~Buffer_1400861A0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Table_1400861A0
{
    char aData[0x20];
    ~Table_1400861A0() { Member_140079D20((D2BucketTable*)this); }
};
struct Objects_1400861A0
{
    char aData[8];
    ~Objects_1400861A0() { sub_0000000140086300((Object_140086300*)this); }
};
struct Entries_1400861A0
{
    char aData[8];
    ~Entries_1400861A0() { sub_00000001400863A0((Object_1400863A0*)this); }
};
struct Pair_1400861A0
{
    char aData[8];
    ~Pair_1400861A0() { sub_0000000140086410((sub_0000000140086410_Pair*)this); }
};
struct Array_1400861A0
{
    char aData[8];
    ~Array_1400861A0() { sub_0000000140086CC0((Array_0000000140086CC0*)this); }
};
struct List_1400861A0
{
    char aData[8];
    ~List_1400861A0() { sub_0000000140087070((List_140087070*)this); }
};

struct Deletable_1400861A0
{
    virtual void Destroy(int nFlags);
};

struct Owned_1400861A0
{
    Deletable_1400861A0* pObject;           // 0x00
    ~Owned_1400861A0()
    {
        if (pObject)
            pObject->Destroy(1);
    }
};

struct Value_140085870
{
    char pad0[0x190];
    Buffer_1400861A0 tFirst;                // 0x190
    char pad1A8[0x1B0 - 0x1A8];
    Buffer_1400861A0 tSecond;               // 0x1B0
    char pad1C8[0x3838 - 0x1C8];
    Array_1400861A0 tArray;                 // 0x3838
    char pad3840[0x5808 - 0x3840];
    List_1400861A0 tList;                   // 0x5808
    char pad5810[0x5820 - 0x5810];
    Objects_1400861A0 tObjects;             // 0x5820
    char pad5828[0x18F90 - 0x5828];
    Entries_1400861A0 tEntries;             // 0x18F90
    char pad18F98[0x19268 - 0x18F98];
    Buffer_1400861A0 tThird;                // 0x19268
    char pad19280[0x193C0 - 0x19280];
    Pair_1400861A0 tPair;                   // 0x193C0
    char pad193C8[0x193F8 - 0x193C8];
    Buffer_1400861A0 tFourth;               // 0x193F8
    Buffer_1400861A0 tFifth;                // 0x19410
    char pad19428[0x19430 - 0x19428];
    Owned_1400861A0 tOwned;                 // 0x19430
    Table_1400861A0 tFirstTable;            // 0x19438
    Table_1400861A0 tSecondTable;           // 0x19458

    ~Value_140085870();
};

// 0x00000001400861A0
Value_140085870::~Value_140085870()
// iblis: differs the destructor; the caller's declaration names it as a function taking the object
{
}
