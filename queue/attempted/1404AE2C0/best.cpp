// 0x00000001404AE2C0  passes an item's quality, base level, type value and ethereal-style flag on to 0x1404AE400
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2ItemDataStrc
{
    int dwQualityNo;                // 0x00
    char pad04[0x14];
    unsigned int dwItemFlags;       // 0x18
    char pad1C[0x34 - 0x1C];
    int nValue34;                   // 0x34
};

struct D2UnitStrc
{
    int dwUnitType;                 // 0x00
    int dwClassId;                  // 0x04
    char pad0x08[0x08];
    D2ItemDataStrc* pItemData;      // 0x10
    char pad18[0x1BD - 0x18];
    uint8_t tableIndex;             // 0x1BD
};

struct D2ItemsTxt
{
    char unk0x00[0x80];
    int dwCode;                     // 0x80
};
struct D2ItemsTxt;
typedef D2ItemsTxt Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nItemId);   // 0x0000000140214DE0

inline int GetQuality(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        if (!pItem->pItemData)
            return 2;
        return pItem->pItemData->dwQualityNo;
    }
    return 2;
}

inline unsigned int CheckFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & nFlag;
    return 0;
}

struct Target_1404AE2C0
{
    void sub_00000001404AE400(int nValue, int nQuality, int nLevel, bool bFlag);   // 0x00000001404AE400
};

// 0x00000001404AE2C0
void sub_00000001404AE2C0(Target_1404AE2C0* pTarget, D2UnitStrc* pItem)
{
    int nQuality = GetQuality(pItem);
    D2_ASSERT(pItem);
    D2_ASSERT(pItem->dwUnitType == 4);
    D2ItemDataStrc* pItemData = pItem->pItemData;
    D2_ASSERT(pItemData);
    int nLevel = pItemData->nValue34;
    D2ItemsTxt* pTxt = sub_0000000140214DE0(pItem->tableIndex, pItem->dwClassId);
    int nValue = 0;
    if (pTxt)
        nValue = pTxt->dwCode;
    pTarget->sub_00000001404AE400(nValue, nQuality, nLevel, CheckFlag(pItem, 0x10) != 0);
}
