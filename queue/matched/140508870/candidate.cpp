struct Object_14050EFB0;
struct String_14025D300;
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
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
Object_14050EFB0* sub_000000014050EFB0(Object_14050EFB0* pThis, Object_14050EFB0* pFrom);   // 0x000000014050EFB0

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

// A string with a 0x9A-character buffer of its own (the capacity's top bit marks that buffer).
struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    ~String_14025D300()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Table_140508870
{
    char* pTable;                           // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    float fValue;                           // 0x18

    Table_140508870(Table_140508870&& tOther)
    {
        float fHeld = tOther.fValue;
        pTable = tOther.pTable;
        pSecond = tOther.pSecond;
        pFirst = tOther.pFirst;
        fValue = fHeld;
        tOther.pSecond = nullptr;
        tOther.pFirst = nullptr;
    }
    Table_140508870& operator=(Table_140508870&& tOther)
    {
        Member_14006EFD0((D2BucketTable*)this);
        float fHeld = tOther.fValue;
        pTable = tOther.pTable;
        pSecond = tOther.pSecond;
        pFirst = tOther.pFirst;
        fValue = fHeld;
        tOther.pSecond = nullptr;
        tOther.pFirst = nullptr;
        return *this;
    }
    ~Table_140508870() { Member_14006EFD0((D2BucketTable*)this); }
};

struct Item_140508870
{
    String_14025D300 tName;                 // 0x00
    Table_140508870 tTable;                 // 0xB8

    Item_140508870(Item_140508870&& tOther) : tName((String_14025D300&&)tOther.tName), tTable((Table_140508870&&)tOther.tTable) {}
};

struct List_140508870
{
    char aUnk00[0x38];
    Item_140508870* pItems;                 // 0x38

    void Swap(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two items.
// 0x0000000140508870
void List_140508870::Swap(unsigned long long nFirst, unsigned long long nSecond)
{
    Item_140508870& tFirst = pItems[nFirst];
    Item_140508870& tSecond = pItems[nSecond];
    Item_140508870 tHeld((Item_140508870&&)tFirst);
    sub_000000014050EFB0((Object_14050EFB0*)&tFirst, (Object_14050EFB0*)&tSecond);
    ((String_14007A040*)&tSecond)->MoveFrom(*(String_14007A040*)&tHeld);
    tSecond.tTable = (Table_140508870&&)tHeld.tTable;
}
