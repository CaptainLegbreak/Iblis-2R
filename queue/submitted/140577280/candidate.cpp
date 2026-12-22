struct Object_14057D9C0;
struct String_1402A5050;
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
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
Object_14057D9C0* sub_000000014057D9C0(Object_14057D9C0* pThis, Object_14057D9C0* pFrom);   // 0x000000014057D9C0

struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

// A string with a 0x9A-character buffer of its own (the capacity's top bit marks that buffer).
struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    ~String_1402A5050()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Table_140577280
{
    char* pTable;                           // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    float fValue;                           // 0x18

    Table_140577280(Table_140577280&& tOther)
    {
        float fHeld = tOther.fValue;
        pTable = tOther.pTable;
        pSecond = tOther.pSecond;
        pFirst = tOther.pFirst;
        fValue = fHeld;
        tOther.pSecond = nullptr;
        tOther.pFirst = nullptr;
    }
    Table_140577280& operator=(Table_140577280&& tOther)
    {
        Member_140079D20((D2BucketTable*)this);
        float fHeld = tOther.fValue;
        pTable = tOther.pTable;
        pSecond = tOther.pSecond;
        pFirst = tOther.pFirst;
        fValue = fHeld;
        tOther.pSecond = nullptr;
        tOther.pFirst = nullptr;
        return *this;
    }
    ~Table_140577280() { Member_140079D20((D2BucketTable*)this); }
};

struct Item_140577280
{
    String_1402A5050 tName;                 // 0x00
    Table_140577280 tTable;                 // 0xB8

    Item_140577280(Item_140577280&& tOther) : tName((String_1402A5050&&)tOther.tName), tTable((Table_140577280&&)tOther.tTable) {}
};

struct List_140577280
{
    char aUnk00[0x38];
    Item_140577280* pItems;                 // 0x38

    void Swap(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two items.
// 0x0000000140577280
void List_140577280::Swap(unsigned long long nFirst, unsigned long long nSecond)
{
    Item_140577280& tFirst = pItems[nFirst];
    Item_140577280& tSecond = pItems[nSecond];
    Item_140577280 tHeld((Item_140577280&&)tFirst);
    sub_000000014057D9C0((Object_14057D9C0*)&tFirst, (Object_14057D9C0*)&tSecond);
    ((String_140088E90*)&tSecond)->MoveFrom(*(String_140088E90*)&tHeld);
    tSecond.tTable = (Table_140577280&&)tHeld.tTable;
}
