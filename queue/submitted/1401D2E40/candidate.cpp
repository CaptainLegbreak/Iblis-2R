#include "D2Assert.h"
#include <algorithm>
#include <cstring>

struct Record_140214DE0
{
    char pad000[0xF8];
    int dwGemOffset;                        // 0x0F8
    char pad0FC[0x1C0 - 0xFC];
};
struct Record_14021A4E0
{
    char pad00[0x20];
    char szLetter[0xA0];                    // 0x20
};
struct D2DataTablesStrc
{
    char pad0000[0x15A0];
    Record_140214DE0* pItemsTxtRecords;     // 0x15A0
    unsigned int nItemsTxtRecords;    // 0x15A8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

struct D2UnitStrc;
struct D2ItemExtraDataStrc
{
    void* pParentInventory;                 // 0x00
    D2UnitStrc* pPreviousItem;              // 0x08
    D2UnitStrc* pNextItem;                  // 0x10
};
struct D2ItemDataStrc
{
    char pad00[0xA0];
    D2ItemExtraDataStrc tExtraData;         // 0xA0
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char pad04[0xC];
    D2UnitStrc* pFirstItem;                 // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    unsigned int dwClassId;                 // 0x004
    char pad008[8];
    D2ItemDataStrc* pItemData;              // 0x010
    char pad018[0x1A5];
    unsigned char nVersion;                 // 0x1BD
};
struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nLength;             // 0x08

    StringView_0000000140077380(const char* szText)
    {
        pData = szText;
        unsigned long long n = *szText ? strlen(szText) : 0;
        nLength = n;
    }

};

void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
struct UNIT;
int ITEMSIsA(UNIT* pItem, int nItemType);   // 0x000000014022CD00
Record_14021A4E0* sub_000000014021A4E0(unsigned char nVersion, int nIndex);   // 0x000000014021A4E0
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
const char* StrGetStringByKey(const StringView_0000000140077380& tName);   // 0x0000000140477D70
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
extern void* g_00000001419018F8;   // 0x00000001419018F8

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;

}
inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwClassId : -1;
}
inline D2UnitStrc* INVENTORY_GetFirstItem(D2InventoryStrc* pInventory)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pFirstItem;
}
inline D2UnitStrc* INVENTORY_CheckItem(D2UnitStrc* pItem)
{
    if (!pItem)
        return nullptr;
    if (pItem->dwUnitType != 4)
        return nullptr;
    return pItem;
}
inline D2ItemExtraDataStrc* GetExtraData(D2UnitStrc* pItem)
{
    return pItem->dwUnitType == 4 && pItem->pItemData ? &pItem->pItemData->tExtraData : nullptr;
}
inline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    if (!pItem)
        return nullptr;
    if (pItem->dwUnitType != 4)
        return nullptr;
    D2ItemExtraDataStrc* pExtraData = GetExtraData(pItem);
    if (!pExtraData)
        return nullptr;
    return pExtraData->pNextItem;
}
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline Record_140214DE0* DATATBLS_GetItemsTxtRecord(unsigned char nVersion, int nItemId)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if (static_cast<unsigned int>(nItemId) >= static_cast<unsigned int>(pDataTables->nItemsTxtRecords))
        return nullptr;
    return &pDataTables->pItemsTxtRecords[static_cast<unsigned int>(nItemId)];
}
inline const char* STR_GetString(unsigned short wKey)
{
    return static_cast<const char*>(sub_0000000140477C70(wKey, g_00000001419018F8));
}
inline const char* STR_GetString(const StringView_0000000140077380& tName)
{
    return StrGetStringByKey(tName);
}
inline void STR_Append(char* szText, const char* szSource)
{
    sub_0000000140B4BB80(szText, 0x400, szSource);
}
inline void STR_CopyN(char* szDest, unsigned long long nSize, const char* szSource)
{
    size_t nLength = std::min(nSize - 1, strlen(szSource));
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = 0;
}

// Appends to a runeword's description the runes set in the item, in order, each by its short name.
// 0x00000001401D2E40
void sub_00000001401D2E40(D2UnitStrc* pItem, char* szText)
{
    unsigned char nVersion = UNITS_GetVersion(pItem);
    D2InventoryStrc* pInventory = static_cast<D2InventoryStrc*>(sub_0000000140236970(pItem));
    if (!pInventory)
        return;
    bool bOpened = false;
    for (D2UnitStrc* pNode = INVENTORY_GetFirstItem(pInventory); pNode; pNode = INVENTORY_GetNextItem(pNode))
    {
        D2UnitStrc* pSocketed = INVENTORY_CheckItem(pNode);
        if (!pSocketed)
            break;
        if (ITEMSIsA(reinterpret_cast<UNIT*>(pSocketed), 75))
        {
            unsigned int nClassId = pSocketed->dwClassId;
            Record_140214DE0* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(nVersion, nClassId);
            if (pItemsTxtRecord->dwGemOffset > 0)
            {
                Record_14021A4E0* pGemsTxtRecord = sub_000000014021A4E0(nVersion, pItemsTxtRecord->dwGemOffset);
                if (pGemsTxtRecord)
                {
                    if (!bOpened)
                    {
                        bOpened = true;
                        STR_Append(szText, STR_GetString(0x501A));
                    }
                    const char* szLetter = STR_GetString(StringView_0000000140077380(pGemsTxtRecord->szLetter));
                    if (szLetter == STR_GetString(StringView_0000000140077380("strMissingString")))
                    {
                        char szShort[6];
                        STR_CopyN(szShort, sizeof(szShort), pGemsTxtRecord->szLetter);
                        STR_Append(szText, szShort);
                    }
                    else
                        STR_Append(szText, szLetter);
                }
            }
        }
    }
    if (bOpened)
    {
        STR_Append(szText, STR_GetString(0x501A));
        STR_Append(szText, STR_GetString(StringView_0000000140077380("newline")));
    }
}
