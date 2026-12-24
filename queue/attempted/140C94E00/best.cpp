// Adds an entry to the store's table under its name: refused (false) when the table already holds 20 entries or the
// name is taken; otherwise the entry is inserted, the store is told about the new name and the entry is submitted.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_140118C00
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    __forceinline String_140118C00(const String_140118C00& other)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), other.pData, other.nSize);
    }
    ~String_140118C00()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Name_140C94E00
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long aStorage[2];             // 0x18

    __forceinline Name_140C94E00(const String_140118C00& other)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), other.pData, other.nSize);
    }
    ~Name_140C94E00()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct Part_140C94E00
{
    void* p000;                             // 0x000
    String_140118C00 tName;                 // 0x008
    char pad030[0x108 - 0x30];
};

struct Entry_140C94E00
{
    Part_140C94E00* pParts;                 // 0x00
    unsigned long long nParts;              // 0x08
    unsigned long long nPartCapacity;       // 0x10
    String_140118C00 tName;                 // 0x18
};

struct Table_140C50850
{
    void* pData;                            // 0x00
    void* p08;                              // 0x08
    unsigned long long nCount;              // 0x10
};
struct Entry_140C50850;
Entry_140C50850* sub_000000014011A2A0(Table_140C50850* pTable, String_1400357E0* pKey);   // 0x000000014011A2A0
struct Iterator_14011B300
{
    void* p00;
    void* p08;
};
void sub_000000014011B300(Table_140C50850* pTable, Iterator_14011B300* pWhere, String_140118C00* pKey, Entry_140C94E00* pEntry);   // 0x000000014011B300
bool sub_0000000140083750(void* pArg);   // 0x0000000140083750

struct Store_140C94E00
{
    Table_140C50850* pTable;                // 0x00

    bool Add(Entry_140C94E00* pEntry);
};
void sub_0000000140C94BB0(Store_140C94E00* pStore, String_140118C00* pName);   // 0x0000000140C94BB0

// 0x0000000140C94E00
bool Store_140C94E00::Add(Entry_140C94E00* pEntry)
{
    String_140118C00 tName(pEntry->tName);
    for (Part_140C94E00* p = pEntry->pParts, *pEnd = pEntry->pParts + pEntry->nParts; p != pEnd; ++p)
    {
        Name_140C94E00 tPartName(p->tName);
    }
    Table_140C50850* pMap = pTable;
    bool bAdded;
    if (pMap->nCount < 0x14 && !sub_000000014011A2A0(pMap, reinterpret_cast<String_1400357E0*>(&pEntry->tName)))
    {
        Iterator_14011B300 tWhere;
        sub_000000014011B300(pMap, &tWhere, &pEntry->tName, pEntry);
        sub_0000000140C94BB0(this, &tName);
        sub_0000000140083750(pEntry);
        bAdded = true;
    }
    else
    {
        bAdded = false;
    }
    return bAdded;
}
