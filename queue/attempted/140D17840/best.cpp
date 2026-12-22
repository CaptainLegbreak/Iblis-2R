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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_14008DCB0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    __forceinline String_14008DCB0(const String_14008DCB0& other)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), other.pData, other.nSize);
    }
    ~String_14008DCB0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Name_140D17840
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long aStorage[2];             // 0x18

    __forceinline Name_140D17840(const String_14008DCB0& other)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), other.pData, other.nSize);
    }
    ~Name_140D17840()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct Part_140D17840
{
    void* p000;                             // 0x000
    String_14008DCB0 tName;                 // 0x008
    char pad030[0x108 - 0x30];
};

struct Entry_140D17840
{
    Part_140D17840* pParts;                 // 0x00
    unsigned long long nParts;              // 0x08
    unsigned long long nPartCapacity;       // 0x10
    String_14008DCB0 tName;                 // 0x18
};

struct Table_140CCB870
{
    void* pData;                            // 0x00
    void* p08;                              // 0x08
    unsigned long long nCount;              // 0x10
};
struct Entry_140CCB870;
Entry_140CCB870* sub_000000014013F6E0(Table_140CCB870* pTable, String_140035890* pKey);   // 0x000000014013F6E0
struct Iterator_140140720
{
    void* p00;
    void* p08;
};
void sub_0000000140140720(Table_140CCB870* pTable, Iterator_140140720* pWhere, String_14008DCB0* pKey, Entry_140D17840* pEntry);   // 0x0000000140140720
bool sub_0000000140094350(void* pArg);   // 0x0000000140094350

struct Store_140D17840
{
    Table_140CCB870* pTable;                // 0x00

    bool Add(Entry_140D17840* pEntry);
};
void sub_0000000140D175F0(Store_140D17840* pStore, String_14008DCB0* pName);   // 0x0000000140D175F0

// 0x0000000140D17840
bool Store_140D17840::Add(Entry_140D17840* pEntry)
{
    String_14008DCB0 tName(pEntry->tName);
    for (Part_140D17840* p = pEntry->pParts, *pEnd = pEntry->pParts + pEntry->nParts; p != pEnd; ++p)
    {
        Name_140D17840 tPartName(p->tName);
    }
    Table_140CCB870* pMap = pTable;
    bool bAdded;
    if (pMap->nCount < 0x14 && !sub_000000014013F6E0(pMap, reinterpret_cast<String_140035890*>(&pEntry->tName)))
    {
        Iterator_140140720 tWhere;
        sub_0000000140140720(pMap, &tWhere, &pEntry->tName, pEntry);
        sub_0000000140D175F0(this, &tName);
        sub_0000000140094350(pEntry);
        bAdded = true;
    }
    else
    {
        bAdded = false;
    }
    return bAdded;
}
