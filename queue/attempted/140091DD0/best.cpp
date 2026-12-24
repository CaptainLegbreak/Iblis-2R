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
struct Record_140214DE0
{
    char pad00[0x40];
    char szUniqueFile[0x20];                // 0x40
    char szSetFile[0x20];                   // 0x60
};
struct Record_14008A210
{
    char pad00[0x66];
    char szFile[1];                         // 0x66
};
struct Record_14008A1A0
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_00000001400376C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x10];                     // 0x18

    String_00000001400376C0(int nValue) { sub_0000000140B4AD00(this, nValue); }
    ~String_00000001400376C0()
    {
        if ((nCapacity & 0x8000000000000000ull) == 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    friend void sub_0000000140B4AD00(String_00000001400376C0* pResult, int nValue);   // 0x0000000140B4AD00
};
struct String_140064800
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    String_140064800(const char* pText);   // 0x0000000140064800
    ~String_140064800()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Tokens_1404AE190;

Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
Record_14008A1A0* sub_000000014008A1A0(unsigned char nVersion, int nId);   // 0x000000014008A1A0
Record_14008A210* sub_000000014008A210(unsigned char nVersion, int nId);   // 0x000000014008A210
Tokens_1404AE190* sub_00000001404ABCE0();   // 0x00000001404ABCE0
const char* sub_00000001404AE2C0(Tokens_1404AE190* pTokens, D2UnitStrc* pUnit);   // 0x00000001404AE2C0
const char* sub_00000001404AE100(Tokens_1404AE190* pTokens, int nClassId);   // 0x00000001404AE100
const char* sub_00000001404ADFB0(Tokens_1404AE190* pTokens, int nUnitType, int nClassId);   // 0x00000001404ADFB0
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
unsigned char sub_0000000140227530(D2UnitStrc* pItem);   // 0x0000000140227530

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    return !pUnit ? 0 : pUnit->nVersion;
}
inline Record_140214DE0* ITEMS_GetRecord(D2UnitStrc* pItem)
{
    if (!pItem)
        return sub_0000000140214DE0(0, -1);
    return sub_0000000140214DE0(pItem->nVersion, pItem->dwClassId);
}
inline unsigned int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    if (!pItem->pItemData)
        return 0;
    return pItem->pItemData->dwFlags & nFlag;
}
inline bool ITEMS_HasSetFile(D2UnitStrc* pItem, Record_140214DE0* pItemsTxt, unsigned char nVersion)
{
    bool bResult = false;
    if (ITEMS_CheckItemFlag(pItem, 0x10) && pItem->pItemData->dwQualityNo == 5)
    {
        Record_14008A210* pRecord = sub_000000014008A210(nVersion, pItem->pItemData->nFileIndex);
        bResult = (pRecord && pRecord->szFile[0]) || (pItemsTxt && pItemsTxt->szSetFile[0]);
    }
    return bResult;
}
inline bool ITEMS_HasUniqueFile(D2UnitStrc* pItem, Record_140214DE0* pItemsTxt, unsigned char nVersion)
{
    bool bResult = false;
    if (ITEMS_CheckItemFlag(pItem, 0x10) && pItem->pItemData->dwQualityNo == 7)
    {
        Record_14008A1A0* pRecord = pItem->pItemData->nFileIndex > 0 ? sub_000000014008A1A0(nVersion, pItem->pItemData->nFileIndex) : nullptr;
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

// 0x0000000140091DD0
String_140064800 sub_0000000140091DD0(D2UnitStrc* pItem)
{
    const unsigned char nVersion = UNITS_GetVersion(pItem);
    Record_140214DE0* pItemsTxt = ITEMS_GetRecord(pItem);
    const bool bSet = ITEMS_HasSetFile(pItem, pItemsTxt, nVersion);
    const bool bUnique = ITEMS_HasUniqueFile(pItem, pItemsTxt, nVersion);
    Tokens_1404AE190* pTokens = sub_00000001404ABCE0();
    const char* szName = sub_00000001404AE2C0(pTokens, pItem);
    char szPath[0x9B] = {};
    sub_0000000140B4CA00(szPath, 0x9B, szPath, "items");
    sub_0000000140B4CA00(szPath, 0x9B, szPath, sub_00000001404AE100(pTokens, pItem->dwClassId));
    bool bOwn;
    if ((bSet || bUnique) && szName)
    {
        bOwn = true;
    }
    else
    {
        bOwn = false;
        szName = sub_00000001404ADFB0(pTokens, pItem->dwUnitType, pItem->dwClassId);
    }
    sub_0000000140B4CA00(szPath, 0x9B, szPath, szName);
    const unsigned int nVariations = sub_0000000140227530(pItem);
    if (nVariations && !bOwn)
    {
        String_00000001400376C0 tNumber(Min<unsigned int>(Max<unsigned int>(1, ITEMS_GetVariation(pItem) + 1), nVariations));
        sub_0000000140B4BB80(szPath, 0x9B, tNumber.pData);
    }
    return String_140064800(szPath);
}
