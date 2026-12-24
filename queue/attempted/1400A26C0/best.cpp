// The path of an item's picture: "items", the item's class and its name. A set or unique item with a picture of its own
// has that one; any other item has its variation's number at the end.
#include "D2Assert.h"

struct D2ItemDataStrc
{
    int dwQualityNo;                        // 0x00
    char pad04[0x18 - 0x04];
    unsigned int dwFlags;                   // 0x18
    char pad1C[0x34 - 0x1C];
    int nFileIndex;                         // 0x34
    char pad38[0x5E - 0x38];
    unsigned char nVariation;               // 0x5E
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char pad008[0x10 - 0x08];
    D2ItemDataStrc* pItemData;              // 0x010
    char pad018[0x1BD - 0x18];
    unsigned char nVersion;                 // 0x1BD
};
struct Record_14025BCE0
{
    char pad00[0x40];
    char szUniqueFile[0x20];                // 0x40
    char szSetFile[0x20];                   // 0x60
};
struct Record_14009A8A0
{
    char pad00[0x66];
    char szFile[1];                         // 0x66
};
struct Record_14009A910
{
    char pad00[0x5E];
    char szFile[1];                         // 0x5E
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_0000000140037770
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x10];                     // 0x18

    String_0000000140037770(int nValue) { sub_0000000140BC5040(this, nValue); }
    ~String_0000000140037770()
    {
        if ((nCapacity & 0x8000000000000000ull) == 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    friend void sub_0000000140BC5040(String_0000000140037770* pResult, int nValue);   // 0x0000000140BC5040
};
struct String_140069D50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    String_140069D50(const char* pText);   // 0x0000000140069D50
    ~String_140069D50()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Tokens_14051C530;

Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
Record_14009A910* sub_000000014009A910(unsigned char nVersion, int nId);   // 0x000000014009A910
Record_14009A8A0* sub_000000014009A8A0(unsigned char nVersion, int nId);   // 0x000000014009A8A0
Tokens_14051C530* sub_000000014051A070();   // 0x000000014051A070
const char* sub_000000014051C660(Tokens_14051C530* pTokens, D2UnitStrc* pUnit);   // 0x000000014051C660
const char* sub_000000014051C4A0(Tokens_14051C530* pTokens, int nClassId);   // 0x000000014051C4A0
const char* sub_000000014051C350(Tokens_14051C530* pTokens, int nUnitType, int nClassId);   // 0x000000014051C350
void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
unsigned char sub_000000014026E410(D2UnitStrc* pItem);   // 0x000000014026E410

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    return !pUnit ? 0 : pUnit->nVersion;
}
inline Record_14025BCE0* ITEMS_GetRecord(D2UnitStrc* pItem)
{
    if (!pItem)
        return sub_000000014025BCE0(0, -1);
    return sub_000000014025BCE0(pItem->nVersion, pItem->dwClassId);
}
inline unsigned int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    if (!pItem->pItemData)
        return 0;
    return pItem->pItemData->dwFlags & nFlag;
}
inline bool ITEMS_HasSetFile(D2UnitStrc* pItem, Record_14025BCE0* pItemsTxt, unsigned char nVersion)
{
    bool bResult = false;
    if (ITEMS_CheckItemFlag(pItem, 0x10) && pItem->pItemData->dwQualityNo == 5)
    {
        Record_14009A8A0* pRecord = sub_000000014009A8A0(nVersion, pItem->pItemData->nFileIndex);
        bResult = (pRecord && pRecord->szFile[0]) || (pItemsTxt && pItemsTxt->szSetFile[0]);
    }
    return bResult;
}
inline bool ITEMS_HasUniqueFile(D2UnitStrc* pItem, Record_14025BCE0* pItemsTxt, unsigned char nVersion)
{
    bool bResult = false;
    if (ITEMS_CheckItemFlag(pItem, 0x10) && pItem->pItemData->dwQualityNo == 7)
    {
        Record_14009A910* pRecord = pItem->pItemData->nFileIndex > 0 ? sub_000000014009A910(nVersion, pItem->pItemData->nFileIndex) : nullptr;
        bResult = (pRecord && pRecord->szFile[0]) || (pItemsTxt && pItemsTxt->szUniqueFile[0]);
    }
    return bResult;
}
inline unsigned int ITEMS_GetVariation(D2UnitStrc* pItem)
{
    return pItem->dwUnitType == 4 && pItem->pItemData ? pItem->pItemData->nVariation : 0;
}
template <class T>
inline T Max(T a, T b)
{
    return a < b ? b : a;
}
template <class T>
inline T Min(T a, T b)
{
    return a < b ? a : b;
}

// 0x00000001400A26C0
String_140069D50 sub_00000001400A26C0(D2UnitStrc* pItem)
{
    const unsigned char nVersion = UNITS_GetVersion(pItem);
    Record_14025BCE0* pItemsTxt = ITEMS_GetRecord(pItem);
    const bool bSet = ITEMS_HasSetFile(pItem, pItemsTxt, nVersion);
    const bool bUnique = ITEMS_HasUniqueFile(pItem, pItemsTxt, nVersion);
    Tokens_14051C530* pTokens = sub_000000014051A070();
    const char* szName = sub_000000014051C660(pTokens, pItem);
    char szPath[0x9B] = {};
    sub_0000000140BC6E70(szPath, 0x9B, szPath, "items");
    sub_0000000140BC6E70(szPath, 0x9B, szPath, sub_000000014051C4A0(pTokens, pItem->dwClassId));
    bool bOwn;
    if ((bSet || bUnique) && szName)
    {
        bOwn = true;
    }
    else
    {
        bOwn = false;
        szName = sub_000000014051C350(pTokens, pItem->dwUnitType, pItem->dwClassId);
    }
    sub_0000000140BC6E70(szPath, 0x9B, szPath, szName);
    const unsigned int nVariations = sub_000000014026E410(pItem);
    if (nVariations && !bOwn)
    {
        String_0000000140037770 tNumber(Min<unsigned int>(Max<unsigned int>(1, ITEMS_GetVariation(pItem) + 1), nVariations));
        sub_0000000140BC5F20(szPath, 0x9B, tNumber.pData);
    }
    return String_140069D50(szPath);
}
