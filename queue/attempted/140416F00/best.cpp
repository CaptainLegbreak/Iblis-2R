// Full Codex PlrTrade444..982; current local recipe/item extensions retained.
#include "D2Assert.h"
using U64=unsigned long long;
struct StatList;
struct D2UnitStrc;
struct ItemData{int quality;char p4[20];unsigned flags;char p1C[28];int level;char p3C[25];unsigned char page;char p56[90];D2UnitStrc*next;};
struct D2UnitStrc{int dwUnitType,dwClassId;char p8[8];ItemData*data;char p18[112];StatList*stats;char p90[301];unsigned char version;};
struct D2InventoryStrc{unsigned signature;char p4[12];D2UnitStrc*first;};
struct D2GameStrc{char p0[260];unsigned char nDifficulty;char p105;unsigned char version;};
struct D2ItemsTxt{char p0[128];unsigned dwCode,dwNormCode,dwUberCode,dwUltraCode;char p90[110];unsigned short wVersion;char p100[58];unsigned char nQuest,nQuestDiffCheck;char p13C[6];unsigned char stackable;};
struct D2ItemStatCostTxt{char p0[20];unsigned char nValShift;};
struct D2CubeInputItem{unsigned short wInputFlags,wItem,wItemID;unsigned char nQuality,nQuantity;};
struct D2CubeOutputItem{unsigned short wItemFlags;char p2[7];unsigned char nType;char pA[74];};
struct D2CubeMainTxt{unsigned char enabled,ladder,cls,nOp;int nParam,nValue;char pC[8];D2CubeInputItem pInputItem[7];char p4C[4];D2CubeOutputItem pOutputItem[3];};
struct D2CubeItemStrc{D2UnitStrc*pItem;int nClassId,nItemLevel;};
struct LinkTable;
struct Tables{char p0[0x258];LinkTable*pItemsLinker;char p260[0x1038];int nItemStatCostTxtRecordCount;};
struct TableSlot{Tables*table;void*other;};
extern TableSlot g_aDataTables[]; // 0x141E14C40
inline Tables* GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].table;}
D2ItemsTxt* sub_000000014025BCE0(unsigned char,unsigned); // 0x14025BCE0
D2ItemStatCostTxt* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int sub_0000000140250EA0(StatList*,int,D2ItemStatCostTxt*); // 0x140250EA0
int sub_0000000140250F10(StatList*,int,D2ItemStatCostTxt*); // 0x140250F10
int sub_0000000140254590(D2UnitStrc*,int,unsigned short); // 0x140254590
int sub_0000000140254690(D2UnitStrc*,int,unsigned short); // 0x140254690
unsigned char sub_0000000140272940(D2UnitStrc*); // 0x140272940
int sub_0000000140272A50(D2UnitStrc*); // 0x140272A50
int sub_0000000140273980(D2UnitStrc*,int); // 0x140273980
int ITEMS_GetFileIndex(D2UnitStrc*); // 0x140273B40
int sub_00000001407D2F30(const LinkTable*,unsigned); // 0x1407D2F30
inline D2UnitStrc* INVENTORY_GetFirstItem(D2InventoryStrc*i){if(i&&i->signature==0x1020304)return i->first;return 0;}
inline D2UnitStrc* INVENTORY_UnitIsItem(D2UnitStrc*u){if(u&&u->dwUnitType==4)return u;return 0;}
inline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc*u){if(u&&u->dwUnitType==4){auto data=u->data;if(data){auto address=reinterpret_cast<U64>(data)+0xA0;if(address)return reinterpret_cast<D2UnitStrc**>(address)[2];}}return 0;}
inline int ITEMS_GetInventoryPage(D2UnitStrc*u){if(u&&u->dwUnitType==4&&u->data)return u->data->page;return 255;}
inline unsigned ITEMS_GetItemFlags(D2UnitStrc*u){if(u&&u->dwUnitType==4&&u->data)return u->data->flags;return 0;}
inline int ITEMS_IsEthereal(D2UnitStrc*u){return ITEMS_GetItemFlags(u)&0x400000;}
inline int ITEMS_GetItemQuality(D2UnitStrc*u){if(u&&u->dwUnitType==4&&u->data)return u->data->quality;return 2;}
inline unsigned ITEMS_GetBaseCode(D2UnitStrc*u){D2_ASSERT(u->dwUnitType==4);auto r=sub_000000014025BCE0(u->version,u->dwClassId);return r?r->dwCode:0;}
inline int ITEMS_GetItemLevel(D2UnitStrc*u){if(u&&u->dwUnitType==4&&u->data){if(u->data->level<1)u->data->level=1;return u->data->level;}return 1;}
inline int ITEMS_CheckIfStackable(D2UnitStrc*u){if(u&&u->dwUnitType==4){auto r=sub_000000014025BCE0(u->version,u->dwClassId);D2_ASSERT(r);return r->stackable;}return 0;}
inline int ITEMS_GetSockets(D2UnitStrc*u){return static_cast<unsigned char>(sub_0000000140272A50(u));}
inline int ITEMS_GetMaxSockets(D2UnitStrc*u){return sub_0000000140272940(u);}
inline int ITEMSIsA(D2UnitStrc*u,int type){return sub_0000000140273980(u,type);}
inline int GAME_GetUnitClassId(D2UnitStrc*u){return u?u->dwClassId:-1;}
inline int STATLIST_UnitGetStatValue(D2UnitStrc*u,int stat,unsigned short layer){if(!u)return 0;auto stats=u->stats;if(!stats)return 0;auto r=sub_00000001400F94C0(u->version,stat);if(!r)return 0;return sub_0000000140250F10(stats,(stat<<16)|layer,r);}
inline int STATLIST_GetUnitBaseStat(D2UnitStrc*u,int stat,unsigned short layer){if(!u)return 0;auto r=sub_00000001400F94C0(u->version,stat);if(!r)return 0;auto stats=u->stats;if(!stats)return 0;return sub_0000000140250EA0(stats,(stat<<16)|layer,r);}
inline int STATLIST_GetUnitStatBonus(D2UnitStrc*u,int stat,unsigned short layer){return sub_0000000140254690(u,stat,layer);}
// 0x140416F00
int sub_0000000140416F00(D2GameStrc* pGame, D2InventoryStrc* pInventory, D2CubeMainTxt* pCubeMainTxt, int nInputIndex, D2CubeItemStrc* pCubeItem, int* pUsedItems)
{
    if (!pInventory)
    {
        return 0;
    }

    D2CubeInputItem& input = pCubeMainTxt->pInputItem[nInputIndex]; // actual modern selected recipe-input subobject
    if (!(input.wInputFlags & 3))
    {
        return 1;
    }

    int bNoStack = 1;
    int nItemCountWithStacks = 0;
    int nQuantity = input.nQuantity;
    if (nQuantity <= 0)
    {
        nQuantity = 1;
    }

    D2ItemsTxt* pInputItemTxtRecord = 0;
    if ((input.wInputFlags & 1) && input.wItem != 0xFFFF)
    {
        pInputItemTxtRecord = sub_000000014025BCE0(pGame->version,input.wItem);
    }

    D2UnitStrc* pItem;
    D2ItemsTxt* pItemsTxtRecord;
    D2ItemStatCostTxt* pItemStatCostTxtRecord;
    int nStatId;
    int nValue;
    unsigned int dwItemCode;
    long long nItemsInCube = 0;
    D2UnitStrc* pNext = INVENTORY_GetFirstItem(pInventory);
    while (pNext)
    {
        D2CubeMainTxt* pRecord = pCubeMainTxt;
        pItem = INVENTORY_UnitIsItem(pNext);
        pNext = INVENTORY_GetNextItem(pNext);
        if (!pItem || ITEMS_GetInventoryPage(pItem) != 3)
        {
            continue;
        }

        ++nItemsInCube;

        const int nItemClassId = pItem->dwClassId;
        pItemsTxtRecord = sub_000000014025BCE0(pGame->version,nItemClassId);
        if (!pItemsTxtRecord)
        {
            continue;
        }

        dwItemCode = ITEMS_GetBaseCode(pItem);

        if (input.wInputFlags & 1)
        {
            if (input.wItem != 0xFFFF)
            {
                if (input.wInputFlags & 0x80)
                {
                    if (dwItemCode == pItemsTxtRecord->dwNormCode)
                    {
                        if (pInputItemTxtRecord->dwCode != pItemsTxtRecord->dwNormCode)
                        {
                            continue;
                        }
                    }
                    else if (dwItemCode == pItemsTxtRecord->dwUberCode)
                    {
                        if (pInputItemTxtRecord->dwCode != pItemsTxtRecord->dwNormCode && pInputItemTxtRecord->dwCode != pItemsTxtRecord->dwUberCode)
                        {
                            continue;
                        }
                    }
                    else if (dwItemCode == pItemsTxtRecord->dwUltraCode)
                    {
                        if (pInputItemTxtRecord->dwCode != pItemsTxtRecord->dwNormCode && pInputItemTxtRecord->dwCode != pItemsTxtRecord->dwUberCode && pInputItemTxtRecord->dwCode != pItemsTxtRecord->dwUltraCode)
                        {
                            continue;
                        }
                    }
                    else
                    {
                        continue;
                    }
                }
                else if (input.wItem != (!pItem ? -1 : pItem->dwClassId))
                {
                    continue;
                }
            }
        }
        else if (input.wInputFlags & 2)
        {
            if (!ITEMSIsA(pItem, input.wItem))
            {
                continue;
            }
        }

        if (input.nQuality && ITEMS_GetItemQuality(pItem) != input.nQuality)
        {
            if (input.nQuality == 9)
            {
                /* no out-of-line quality9 action in current body */
            }
            continue;
        }

        if ((input.wInputFlags & 0x40) && ITEMS_GetFileIndex(pItem) != input.wItemID - 1)
        {
            continue;
        }

        if (input.wInputFlags & 4)
        {
            if (ITEMS_GetSockets(pItem) > 0)
            {
                continue;
            }
        }
        else if (input.wInputFlags & 8)
        {
            if (ITEMS_GetSockets(pItem) <= 0)
            {
                continue;
            }
        }

        if (input.wInputFlags & 0x20)
        {
            if (ITEMS_IsEthereal(pItem))
            {
                continue;
            }
        }
        else if (input.wInputFlags & 0x10)
        {
            if (!ITEMS_IsEthereal(pItem))
            {
                continue;
            }
        }

        if (input.wInputFlags & 0x100)
        {
            if (dwItemCode != pItemsTxtRecord->dwNormCode)
            {
                continue;
            }
        }
        else if (input.wInputFlags & 0x200)
        {
            if (dwItemCode != pItemsTxtRecord->dwUberCode)
            {
                continue;
            }
        }
        else if (input.wInputFlags & 0x400)
        {
            if (dwItemCode != pItemsTxtRecord->dwUltraCode)
            {
                continue;
            }
        }

        if ((input.wInputFlags & 0x800) && (ITEMS_GetItemFlags(pItem) & 0x4000000))
        {
            continue;
        }

        if ((input.wInputFlags & 0x1000) && !(ITEMS_GetItemFlags(pItem) & 0x10)) continue;

        if (pRecord->nOp == 28 && pItemsTxtRecord->nQuest && pItemsTxtRecord->nQuestDiffCheck && STATLIST_UnitGetStatValue(pItem, 356, 0) != pGame->nDifficulty)
        {
            continue;
        }

        if (!nInputIndex && (pRecord->pOutputItem[0].nType == 255 || pRecord->pOutputItem[0].nType == 254) && (pRecord->pOutputItem[0].wItemFlags & 2) && !ITEMS_GetMaxSockets(pItem))
        {
            continue;
        }

        if (!nInputIndex && (pRecord->pOutputItem[0].wItemFlags & 1) && pItemsTxtRecord->nQuest) continue;

        if (nItemsInCube < 48 && pUsedItems[nItemsInCube - 1])
        {
            continue;
        }

        if (!nInputIndex)
        {
            if (pRecord->nOp)
            {
                switch (pRecord->nOp)
                {
                case 15:
                {
                    nStatId = pRecord->nParam;
                    if (nStatId >= 0 && nStatId <= GetTables(pGame->version)->nItemStatCostTxtRecordCount)
                    {
                        pItemStatCostTxtRecord = sub_00000001400F94C0(pGame->version,nStatId);
                        if (!pItemStatCostTxtRecord)
                        {
                            continue;
                        }

                        nValue = pRecord->nValue >> pItemStatCostTxtRecord->nValShift;
                        if (sub_0000000140254590(pItem, nStatId, 0) < nValue)
                        {
                            continue;
                        }
                    }
                    break;
                }
                case 16:
                {
                    nStatId = pRecord->nParam;
                    if (nStatId >= 0 && nStatId <= GetTables(pGame->version)->nItemStatCostTxtRecordCount)
                    {
                        pItemStatCostTxtRecord = sub_00000001400F94C0(pGame->version,nStatId);
                        if (!pItemStatCostTxtRecord)
                        {
                            continue;
                        }

                        nValue = pRecord->nValue >> pItemStatCostTxtRecord->nValShift;
                        if (sub_0000000140254590(pItem, nStatId, 0) > nValue)
                        {
                            continue;
                        }
                    }
                    break;
                }
                case 17:
                {
                    nStatId = pRecord->nParam;
                    if (nStatId >= 0 && nStatId <= GetTables(pGame->version)->nItemStatCostTxtRecordCount)
                    {
                        pItemStatCostTxtRecord = sub_00000001400F94C0(pGame->version,nStatId);
                        if (!pItemStatCostTxtRecord)
                        {
                            continue;
                        }

                        nValue = pRecord->nValue >> pItemStatCostTxtRecord->nValShift;
                        if (sub_0000000140254590(pItem, nStatId, 0) == nValue)
                        {
                            continue;
                        }
                    }
                    break;
                }
                case 18:
                {
                    nStatId = pRecord->nParam;
                    if (nStatId >= 0 && nStatId <= GetTables(pGame->version)->nItemStatCostTxtRecordCount)
                    {
                        pItemStatCostTxtRecord = sub_00000001400F94C0(pGame->version,nStatId);
                        if (!pItemStatCostTxtRecord)
                        {
                            continue;
                        }

                        nValue = pRecord->nValue >> pItemStatCostTxtRecord->nValShift;
                        if (sub_0000000140254590(pItem, nStatId, 0) != nValue)
                        {
                            continue;
                        }
                    }
                    break;
                }
                case 19:
                {
                    nStatId = pRecord->nParam;
                    if (nStatId >= 0 && nStatId <= GetTables(pGame->version)->nItemStatCostTxtRecordCount)
                    {
                        pItemStatCostTxtRecord = sub_00000001400F94C0(pGame->version,nStatId);
                        if (!pItemStatCostTxtRecord)
                        {
                            continue;
                        }

                        nValue = pRecord->nValue >> pItemStatCostTxtRecord->nValShift;
                        if (STATLIST_GetUnitBaseStat(pItem, nStatId, 0) < nValue)
                        {
                            continue;
                        }
                    }
                    break;
                }
                case 20:
                {
                    nStatId = pRecord->nParam;
                    if (nStatId >= 0 && nStatId <= GetTables(pGame->version)->nItemStatCostTxtRecordCount)
                    {
                        pItemStatCostTxtRecord = sub_00000001400F94C0(pGame->version,nStatId);
                        if (!pItemStatCostTxtRecord)
                        {
                            continue;
                        }

                        nValue = pRecord->nValue >> pItemStatCostTxtRecord->nValShift;
                        if (STATLIST_GetUnitBaseStat(pItem, nStatId, 0) > nValue)
                        {
                            continue;
                        }
                    }
                    break;
                }
                case 21:
                {
                    nStatId = pRecord->nParam;
                    if (nStatId >= 0 && nStatId <= GetTables(pGame->version)->nItemStatCostTxtRecordCount)
                    {
                        pItemStatCostTxtRecord = sub_00000001400F94C0(pGame->version,nStatId);
                        if (!pItemStatCostTxtRecord)
                        {
                            continue;
                        }

                        nValue = pRecord->nValue >> pItemStatCostTxtRecord->nValShift;
                        if (STATLIST_GetUnitBaseStat(pItem, nStatId, 0) == nValue)
                        {
                            continue;
                        }
                    }
                    break;
                }
                case 22:
                {
                    nStatId = pRecord->nParam;
                    if (nStatId >= 0 && nStatId <= GetTables(pGame->version)->nItemStatCostTxtRecordCount)
                    {
                        pItemStatCostTxtRecord = sub_00000001400F94C0(pGame->version,nStatId);
                        if (!pItemStatCostTxtRecord)
                        {
                            continue;
                        }

                        nValue = pRecord->nValue >> pItemStatCostTxtRecord->nValShift;
                        if (STATLIST_GetUnitBaseStat(pItem, nStatId, 0) != nValue)
                        {
                            continue;
                        }
                    }
                    break;
                }
                case 23:
                {
                    nStatId = pRecord->nParam;
                    if (nStatId >= 0 && nStatId <= GetTables(pGame->version)->nItemStatCostTxtRecordCount)
                    {
                        pItemStatCostTxtRecord = sub_00000001400F94C0(pGame->version,nStatId);
                        if (!pItemStatCostTxtRecord)
                        {
                            continue;
                        }

                        nValue = pRecord->nValue >> pItemStatCostTxtRecord->nValShift;
                        if (STATLIST_GetUnitStatBonus(pItem, nStatId, 0) < nValue)
                        {
                            continue;
                        }
                    }
                    break;
                }
                case 24:
                {
                    nStatId = pRecord->nParam;
                    if (nStatId >= 0 && nStatId <= GetTables(pGame->version)->nItemStatCostTxtRecordCount)
                    {
                        pItemStatCostTxtRecord = sub_00000001400F94C0(pGame->version,nStatId);
                        if (!pItemStatCostTxtRecord)
                        {
                            continue;
                        }

                        nValue = pRecord->nValue >> pItemStatCostTxtRecord->nValShift;
                        if (STATLIST_GetUnitStatBonus(pItem, nStatId, 0) > nValue)
                        {
                            continue;
                        }
                    }
                    break;
                }
                case 25:
                {
                    nStatId = pRecord->nParam;
                    if (nStatId >= 0 && nStatId <= GetTables(pGame->version)->nItemStatCostTxtRecordCount)
                    {
                        pItemStatCostTxtRecord = sub_00000001400F94C0(pGame->version,nStatId);
                        if (!pItemStatCostTxtRecord)
                        {
                            continue;
                        }

                        nValue = pRecord->nValue >> pItemStatCostTxtRecord->nValShift;
                        if (STATLIST_GetUnitStatBonus(pItem, nStatId, 0) == nValue)
                        {
                            continue;
                        }
                    }
                    break;
                }
                case 26:
                {
                    nStatId = pRecord->nParam;
                    if (nStatId >= 0 && nStatId <= GetTables(pGame->version)->nItemStatCostTxtRecordCount)
                    {
                        pItemStatCostTxtRecord = sub_00000001400F94C0(pGame->version,nStatId);
                        if (!pItemStatCostTxtRecord)
                        {
                            continue;
                        }

                        nValue = pRecord->nValue >> pItemStatCostTxtRecord->nValShift;
                        if (STATLIST_GetUnitStatBonus(pItem, nStatId, 0) != nValue)
                        {
                            continue;
                        }
                    }
                    break;
                }
                case 27:
                {
                    if (ITEMS_GetFileIndex(pItem) == pRecord->nValue)
                    {
                        continue;
                    }
                    break;
                }
                default:
                    break;
                }
            }

            for (int i = 0; i < 3; ++i)
            {
                pCubeItem[i].nItemLevel = ITEMS_GetItemLevel(pItem);

                if (pRecord->pOutputItem[0].wItemFlags & 1)
                {
                    pCubeItem[i].pItem = pItem;
                }

                if (pRecord->pOutputItem[0].nType == 255)
                {
                    pCubeItem[i].pItem = pItem;
                    pCubeItem[i].nClassId = GAME_GetUnitClassId(pItem);

                    if (pRecord->pOutputItem[0].wItemFlags & 0x80)
                    {
                        if (pItemsTxtRecord->dwUberCode != 0x20202020)
                        {
                            const int nClassId = sub_00000001407D2F30(GetTables(pGame->version)->pItemsLinker, pItemsTxtRecord->dwUberCode);
                            if (nClassId >= 0)
                            {
                                D2ItemsTxt* pLinkItemsTxtRecord = sub_000000014025BCE0(pGame->version,nClassId);
                                if (pLinkItemsTxtRecord && (pGame->version != 1 || pLinkItemsTxtRecord->wVersion < 100))
                                {
                                    pCubeItem[i].nClassId = nClassId;
                                }
                            }
                        }
                    }
                    else if (pRecord->pOutputItem[0].wItemFlags & 0x100)
                    {
                        if (pItemsTxtRecord->dwUltraCode != 0x20202020)
                        {
                            const int nClassId = sub_00000001407D2F30(GetTables(pGame->version)->pItemsLinker, pItemsTxtRecord->dwUltraCode);
                            if (nClassId >= 0)
                            {
                                D2ItemsTxt* pLinkItemsTxtRecord = sub_000000014025BCE0(pGame->version,nClassId);
                                if (pLinkItemsTxtRecord && (pGame->version != 1 || pLinkItemsTxtRecord->wVersion < 100))
                                {
                                    pCubeItem[i].nClassId = nClassId;
                                }
                            }
                        }
                    }
                }
                else if (pRecord->pOutputItem[0].nType == 254)
                {
                    pCubeItem[i].pItem = pItem;
                    pCubeItem[i].nClassId = -1;

                    if (pRecord->pOutputItem[0].wItemFlags & 0x80)
                    {
                        if (pItemsTxtRecord->dwUberCode != 0x20202020)
                        {
                            const int nClassId = sub_00000001407D2F30(GetTables(pGame->version)->pItemsLinker, pItemsTxtRecord->dwUberCode);
                            if (nClassId >= 0)
                            {
                                D2ItemsTxt* pLinkItemsTxtRecord = sub_000000014025BCE0(pGame->version,nClassId);
                                if (pLinkItemsTxtRecord && (pGame->version != 1 || pLinkItemsTxtRecord->wVersion < 100))
                                {
                                    pCubeItem[i].nClassId = nClassId;
                                }
                            }
                        }
                    }
                    else if (pRecord->pOutputItem[0].wItemFlags & 0x100)
                    {
                        if (pItemsTxtRecord->dwUltraCode != 0x20202020)
                        {
                            const int nClassId = sub_00000001407D2F30(GetTables(pGame->version)->pItemsLinker, pItemsTxtRecord->dwUltraCode);
                            if (nClassId >= 0)
                            {
                                D2ItemsTxt* pLinkItemsTxtRecord = sub_000000014025BCE0(pGame->version,nClassId);
                                if (pLinkItemsTxtRecord && (pGame->version != 1 || pLinkItemsTxtRecord->wVersion < 100))
                                {
                                    pCubeItem[i].nClassId = nClassId;
                                }
                            }
                        }
                    }
                }
            }
        }

        if (nItemsInCube < 48)
        {
            pUsedItems[nItemsInCube - 1] = 1;
        }

        ++nItemCountWithStacks;
        if (ITEMS_CheckIfStackable(pItem))
        {
            bNoStack = 0;
        }
    }

    if (!bNoStack)
    {
        return nItemCountWithStacks >= nQuantity;
    }

    return nItemCountWithStacks == nQuantity;
}



