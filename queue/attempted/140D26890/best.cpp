extern const char g_000000014179CC90[];   // 0x000000014179CC90

struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401EB9D0() {}
    StringView_1401EB9D0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

extern "C" unsigned long long __cdecl strlen(const char* p);
#pragma intrinsic(strlen)

struct Array_140CF2DF0;
void sub_0000000140CF2DF0(Array_140CF2DF0* pArray);   // 0x0000000140CF2DF0

struct List_140D1F270
{
    void* pData; unsigned long long nCount; long long nCapacity;
    List_140D1F270() : pData(nullptr), nCount(0), nCapacity(0) {}
    ~List_140D1F270() { sub_0000000140CF2DF0((Array_140CF2DF0*)this); }
};

struct Owner_140D26890;
struct Record_140D26890
{
    unsigned char nId;                      // 0x00
    char pad01;
    char szKey[1];                          // 0x02
};

struct Object_140D1F270
{
    const void* pVtbl;               // 0x00
    bool b08;                        // 0x08
    void* p10;                       // 0x10
    const char* p18;                 // 0x18
    unsigned long long p20;          // 0x20
    bool b28;                        // 0x28
    void* p30;                       // 0x30
    void* p38;                       // 0x38
    bool b40;                        // 0x40
    List_140D1F270 tList;            // 0x48
    void* p60;                       // 0x60
};

struct Map_140D273D0;
struct InsertResult_140D273D0
{
    void* pNode;                            // 0x00
    bool bInserted;                         // 0x08
};
InsertResult_140D273D0* sub_0000000140D273D0(Map_140D273D0* pMap, InsertResult_140D273D0* pResult, const unsigned char* pKey, const Object_140D1F270* pValue);   // 0x0000000140D273D0

inline const char* Lookup_140D26890(const StringView_1401EB9D0& tKey)
{
    return (const char*)sub_00000001404C3C50(&tKey);
}

inline InsertResult_140D273D0 Insert_140D26890(Map_140D273D0* pMap, const unsigned char& nKey, const Object_140D1F270& tValue)
{
    InsertResult_140D273D0 tResult;
    sub_0000000140D273D0(pMap, &tResult, &nKey, &tValue);
    return tResult;
}

struct Owner_140D26890
{
    char pad00[0x48];
    char tMap[0x28];                        // 0x48
};

// Registers an entry for the record under its id: looks up the record's display text, drops a leading "[xx]" tag up to
// the last ']', and inserts an entry naming that text and this owner unless the id is already there.
// 0x0000000140D26890
void sub_0000000140D26890(Owner_140D26890* pThis, Record_140D26890* pRecord)
{
    Map_140D273D0* pMap = (Map_140D273D0*)pThis->tMap;
    Object_140D1F270 tEntry;
    tEntry.pVtbl = g_000000014179CC90;
    tEntry.p10 = pRecord;
    tEntry.b28 = false;
    tEntry.p30 = pThis;
    tEntry.p38 = nullptr;
    tEntry.b40 = false;
    tEntry.p60 = nullptr;
    const char* pText = Lookup_140D26890(StringView_1401EB9D0(pRecord->szKey, pRecord->szKey[0] ? strlen(pRecord->szKey) : 0));
    unsigned long long i = strlen(pText);
    while (i && pText[i] != ']')
        --i;
    if (pText[i] == ']' && i >= 3 && pText[i - 3] == '[')
        pText = pText + i + 1;
    StringView_1401EB9D0 tName(pText, pText[0] ? strlen(pText) : 0);
    tEntry.p18 = tName.pData;
    tEntry.p20 = tName.nSize;
    tEntry.b08 = true;
    unsigned char nId = pRecord->nId;
    Insert_140D26890(pMap, nId, tEntry);
}
