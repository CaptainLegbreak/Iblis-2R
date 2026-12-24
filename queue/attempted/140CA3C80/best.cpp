extern const char g_00000001416AF728[];   // 0x00000001416AF728

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401A9400() {}
    StringView_1401A9400(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

extern "C" unsigned long long __cdecl strlen(const char* p);
#pragma intrinsic(strlen)

struct Array_140BDC5E0;
void sub_0000000140BDC5E0(Array_140BDC5E0* pArray);   // 0x0000000140BDC5E0

struct List_140C9C660
{
    void* pData; unsigned long long nCount; long long nCapacity;
    List_140C9C660() : pData(nullptr), nCount(0), nCapacity(0) {}
    ~List_140C9C660() { sub_0000000140BDC5E0((Array_140BDC5E0*)this); }
};

struct Owner_140CA3C80;
struct Record_140CA3C80
{
    unsigned char nId;                      // 0x00
    char pad01;
    char szKey[1];                          // 0x02
};

struct Object_140C9C660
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
    List_140C9C660 tList;            // 0x48
    void* p60;                       // 0x60
};

struct Map_140CA47C0;
struct InsertResult_140CA47C0
{
    void* pNode;                            // 0x00
    bool bInserted;                         // 0x08
};
InsertResult_140CA47C0* sub_0000000140CA47C0(Map_140CA47C0* pMap, InsertResult_140CA47C0* pResult, const unsigned char* pKey, const Object_140C9C660* pValue);   // 0x0000000140CA47C0

inline const char* Lookup_140CA3C80(const StringView_1401A9400& tKey)
{
    return (const char*)sub_0000000140477D70(&tKey);
}

inline InsertResult_140CA47C0 Insert_140CA3C80(Map_140CA47C0* pMap, const unsigned char& nKey, const Object_140C9C660& tValue)
{
    InsertResult_140CA47C0 tResult;
    sub_0000000140CA47C0(pMap, &tResult, &nKey, &tValue);
    return tResult;
}

struct Owner_140CA3C80
{
    char pad00[0x48];
    char tMap[0x28];                        // 0x48
};

// Registers an entry for the record under its id: looks up the record's display text, drops a leading "[xx]" tag up to
// the last ']', and inserts an entry naming that text and this owner unless the id is already there.
// 0x0000000140CA3C80
void sub_0000000140CA3C80(Owner_140CA3C80* pThis, Record_140CA3C80* pRecord)
{
    Map_140CA47C0* pMap = (Map_140CA47C0*)pThis->tMap;
    Object_140C9C660 tEntry;
    tEntry.pVtbl = g_00000001416AF728;
    tEntry.p10 = pRecord;
    tEntry.b28 = false;
    tEntry.p30 = pThis;
    tEntry.p38 = nullptr;
    tEntry.b40 = false;
    tEntry.p60 = nullptr;
    const char* pText = Lookup_140CA3C80(StringView_1401A9400(pRecord->szKey, pRecord->szKey[0] ? strlen(pRecord->szKey) : 0));
    unsigned long long i = strlen(pText);
    while (i && pText[i] != ']')
        --i;
    if (pText[i] == ']' && i >= 3 && pText[i - 3] == '[')
        pText = pText + i + 1;
    StringView_1401A9400 tName(pText, pText[0] ? strlen(pText) : 0);
    tEntry.p18 = tName.pData;
    tEntry.p20 = tName.nSize;
    tEntry.b08 = true;
    unsigned char nId = pRecord->nId;
    Insert_140CA3C80(pMap, nId, tEntry);
}
