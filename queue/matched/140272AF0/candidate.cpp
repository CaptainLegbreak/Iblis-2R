typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct StatList;
struct ItemData_140272AF0
{
    int nQuality;                           // 0x00
    char aUnk04[0x14];                      // 0x04
    unsigned int nFlags;                    // 0x18
};
struct Unit
{
    int type;                               // 0x00
    unsigned int classId;                   // 0x04
    char aUnk08[8];                         // 0x08
    ItemData_140272AF0* pItemData;          // 0x10
    char aUnk18[0x70];                      // 0x18
    StatList* stats;                        // 0x88
    char aUnk90[0x12D];                     // 0x90
    uint8_t tableIndex;                       // 0x1BD
};
struct Record_14025BCE0
{
    char aUnk000[0x11E];                    // 0x000
    uint8_t nWidth;                         // 0x11E
    uint8_t nHeight;                        // 0x11F
};
struct Record_1400F94C0;
struct StatRecord;

Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
Record_1400F94C0* sub_00000001400F94C0(uint8_t nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList* pStats, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
unsigned char sub_0000000140272940(Unit* item);   // 0x0000000140272940
void STATLIST_SetUnitStat(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410

enum { UNIT_ITEM = 4, STAT_ITEM_NUMSOCKETS = 0xC2, IFLAG_SOCKETED = 0x800 };
enum { ITEMQUAL_SUPERIOR = 3, ITEMQUAL_MAGIC = 4, ITEMQUAL_SET, ITEMQUAL_RARE, ITEMQUAL_UNIQUE, ITEMQUAL_CRAFT, ITEMQUAL_TEMPERED };

inline int GetStat(Unit* pUnit, int nStat)
{
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = (StatRecord*)sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, nStat << 16, pRecord);
}
inline unsigned int ITEMS_GetItemQuality(Unit* pItem)
{
    if (pItem && pItem->type == UNIT_ITEM && pItem->pItemData)
        return pItem->pItemData->nQuality;
    return 2;
}
inline void ITEMS_SetItemFlag(Unit* pItem, unsigned int nFlag)
{
    if (pItem && pItem->type == UNIT_ITEM && pItem->pItemData)
        pItem->pItemData->nFlags |= nFlag;
}
inline void ITEMS_GetDimensions(Unit* pItem, uint8_t* pWidth, uint8_t* pHeight)
{
    if (Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->classId))
    {
        *pWidth = pRecord->nWidth;
        *pHeight = pRecord->nHeight;
    }
}
#define D2_Min(a, b) ((a) < (b) ? (a) : (b))
#define D2_Max(a, b) ((a) > (b) ? (a) : (b))

// Gives an item sockets: as many as asked (at least one), up to what its size, quality and type allow.
// 0x0000000140272AF0
void sub_0000000140272AF0(Unit* pItem, int nSockets)
{
    if (!pItem || pItem->type != UNIT_ITEM)
        return;

    uint8_t nWidth = 0;
    uint8_t nHeight = 0;
    ITEMS_GetDimensions(pItem, &nWidth, &nHeight);
    const unsigned int nCells = nWidth * nHeight;
    unsigned int nMax = nCells > 6 ? 6 : nCells;
    if (nCells)
    {
        switch ((int)ITEMS_GetItemQuality(pItem))
        {
        case ITEMQUAL_SET:
        case ITEMQUAL_UNIQUE:
        {
            const int nStat = GetStat(pItem, STAT_ITEM_NUMSOCKETS);
            if (nStat > 0)
                nSockets = nStat;
            else
                nMax = D2_Min(nMax, 1u);
            break;
        }
        case ITEMQUAL_RARE:
            nMax = D2_Min(nMax, 2u);
            break;
        case ITEMQUAL_MAGIC:
            nMax = D2_Min(nMax, 4u);
            break;
        case ITEMQUAL_CRAFT:
        case ITEMQUAL_TEMPERED:
            nMax = D2_Min(nMax, 3u);
            break;
        }
        nMax = D2_Min(nMax, sub_0000000140272940(pItem));
        int nCount = D2_Max(nSockets, 1);
        nCount = D2_Min(nCount, (int)nMax);
        if (nCount > 0)
        {
            ITEMS_SetItemFlag(pItem, IFLAG_SOCKETED);
            STATLIST_SetUnitStat(pItem, STAT_ITEM_NUMSOCKETS, nCount, 0);
        }
    }
}
