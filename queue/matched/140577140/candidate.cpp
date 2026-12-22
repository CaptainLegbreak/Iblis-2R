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

struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10
    char aBuffer[0x9B];                         // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    ~String_1402A5050()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Table_140577140
{
    void* pTable;                               // 0x00
    void* pFirst;                               // 0x08
    void* pSecond;                              // 0x10
    float fLoad;                                // 0x18

    Table_140577140(Table_140577140&& other)
        : pFirst(nullptr)
    {
        pTable = other.pTable;
        fLoad = other.fLoad;
        pSecond = other.pSecond;
        pFirst = other.pFirst;
        other.pSecond = nullptr;
        other.pFirst = nullptr;
    }
    ~Table_140577140() { Member_140079D20((D2BucketTable*)this); }
};

struct Entry_140577140
{
    String_1402A5050 tName;                     // 0x00
    Table_140577140 tTable;                     // 0xB8

    Entry_140577140(Entry_140577140&& other)
        : tName(static_cast<String_1402A5050&&>(other.tName)), tTable(static_cast<Table_140577140&&>(other.tTable)) {}
};

struct Object_14057D9C0;
Object_14057D9C0* sub_000000014057D9C0(Object_14057D9C0* pThis, Object_14057D9C0* pFrom);   // 0x000000014057D9C0

struct Pool_140577140
{
    char aPad00[0x38];
    Entry_140577140* pFirst;                    // 0x38
    Entry_140577140* pLast;                     // 0x40

    void SwapAndPop(unsigned long long nIndex);
};

// Removes an entry by moving the last one over it.
// 0x0000000140577140
void Pool_140577140::SwapAndPop(unsigned long long nIndex)
{
    Entry_140577140 tLast(static_cast<Entry_140577140&&>(pLast[-1]));
    sub_000000014057D9C0((Object_14057D9C0*)&pFirst[nIndex], (Object_14057D9C0*)&tLast);
    pLast[-1].~Entry_140577140();
    --pLast;
}
