#include "D2Assert.h"
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
struct Record_140214DE0
{
    char pad000[0xD4];
    int nMaxDefence;                        // 0x0D4
    int nMinDefence;                        // 0x0D8
};
struct ItemData_1402865D0
{
    int dwQualityNo;                        // 0x00
    char pad04[0x18 - 0x04];
    unsigned int dwItemFlags;               // 0x18
};
struct Unit
{
    int dwUnitType;                         // 0x000
    unsigned int dwClassId;                          // 0x004
    char pad008[8];
    ItemData_1402865D0* pItemData;           // 0x010
    char pad018[0x1BD - 0x18];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
int ITEMSIsA(void*,int);   // 0x000000014022CD00
void sub_00000001402DE7A0(Unit* pItem);   // 0x00000001402DE7A0
Record_140214DE0* sub_0000000140214DE0(unsigned int nVersion, uint32_t nIndex);   // 0x0000000140214DE0
// iblis: differs the null case here clears the whole of ecx, as for a full-width number
void STATLIST_SetUnitStat(Unit* p, int stat, int value, unsigned short layer);   // 0x000000014020E5D0
void ITEMMODS_AssignProperty(int nKind, void* pGame, Unit* pItem, int nFirst, int nSecond);   // 0x00000001402866E0

inline int GetClass(Unit* p) { return p ? p->dwClassId : -1; }
inline int GetVersion(Unit* p) { return p ? p->nItemsTxtVersion : 0; }
inline int GetClass2(Unit* p) { if (!p) return -1; return p->dwClassId; }
inline int GetVersion2(Unit* p) { if (!p) return 0; return p->nItemsTxtVersion; }
inline int GetClass3(Unit* p) { int n = -1; if (p) n = p->dwClassId; return n; }
inline int GetVersion3(Unit* p) { int n = 0; if (p) n = p->nItemsTxtVersion; return n; }
inline Record_140214DE0* GetItemRecord_1402865D0(Unit* pItem)
{
    Record_140214DE0* pRecord = sub_0000000140214DE0(!pItem ? 0 : pItem->nItemsTxtVersion, !pItem ? 0xFFFFFFFF : pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord;
}
inline unsigned int GetFlag_1402865D0(Unit* pItem, unsigned int nFlag)
{
    if (!pItem || pItem->dwUnitType != 4 || !pItem->pItemData)
        return 0;
    return pItem->pItemData->dwItemFlags & nFlag;
}
inline int GetQuality_1402865D0(Unit* pItem)
{
    if (!pItem || pItem->dwUnitType != 4 || !pItem->pItemData)
        return 2;
    return pItem->pItemData->dwQualityNo;
}

inline int GetDef(Unit* p, Record_140214DE0* r) { if (GetFlag_1402865D0(p, 0x10000000)) return r->nMinDefence; return r->nMaxDefence; }
// Gives a new item its defence and, unless it is a plain one, its properties.
// 0x00000001402865D0
void sub_00000001402865D0(void* pGame, Unit* pItem)
{
    if (ITEMSIsA(pItem, 0x2D))
        sub_00000001402DE7A0(pItem);
    if (ITEMSIsA(pItem, 0x32))
    {
        const int nValue = GetDef(pItem, GetItemRecord_1402865D0(pItem));
        STATLIST_SetUnitStat(pItem, 0x1F, nValue, 0);
    }
    const int nQuality = GetQuality_1402865D0(pItem);
    if (nQuality != 2)
        ITEMMODS_AssignProperty(3 + (nQuality != 7), pGame, pItem, 0, 0);
}
