#include "D2Assert.h"

struct D2ItemDataStrc
{
    int dwQualityNo;                        // 0x00
    char pad04[0x14];
    unsigned int dwItemFlags;               // 0x18
    char pad1C[0x18];
    int dwFileIndex;                        // 0x34
};
struct D2PlayerDataStrc_1402DFA80
{
    char pad000[0xF0];
    struct Entry_1402DFA80* pEntry;         // 0xF0
    char pad0F8[0x220 - 0xF8];
    char tRecords[1];                       // 0x220
};
struct Entry_1402DFA80
{
    char pad00[0x18];
    void* pValue;                           // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad04[0xC];
    union
    {
        D2ItemDataStrc* pItemData;
        D2PlayerDataStrc_1402DFA80* pPlayerData;
    };                                      // 0x10
};
struct Runeword_14022C850
{
    char pad00[0x46];
    unsigned short wId;                     // 0x46
};
Runeword_14022C850* sub_000000014022C850(D2UnitStrc* pItem, int nParam);   // 0x000000014022C850
void* sub_000000014029BE40(void* pRecords, unsigned char nKind, int nId);   // 0x000000014029BE40

struct Collect_1402DFA80
{
    D2UnitStrc** ppItem;                    // 0x00
    void** ppList;                          // 0x08
    int* pMax;                              // 0x10
    int* pCount;                            // 0x18
};

inline D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
        return pItem->pItemData;
    return nullptr;
}

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem);
    if (!pItemData)
        return 0;
    return pItemData->dwItemFlags & dwFlag;
}

inline Entry_1402DFA80* PLAYER_GetEntry(D2UnitStrc* pPlayer)
{
    if (pPlayer->dwUnitType == 0)
        return pPlayer->pPlayerData->pEntry;
    return nullptr;
}

// Party-member walk callback: adds the player's entry to the list unless the player already has a record for the item
// (its runeword when it is one, else its unique or set id).
// 0x00000001402DFA80
void sub_00000001402DFA80(void* pGame, void* pUnused, D2UnitStrc* pPlayer, Collect_1402DFA80* pCollect)
{
    int* pMax = pCollect->pMax;
    int* pCount = pCollect->pCount;
    void** ppList = pCollect->ppList;
    D2UnitStrc** ppItem = pCollect->ppItem;
    D2_ASSERT(*pCount < *pMax);
    D2_ASSERT(pPlayer && pPlayer->dwUnitType == 0);
    D2PlayerDataStrc_1402DFA80* pPlayerData = pPlayer->pPlayerData;
    void* pRecords = nullptr;
    if (pPlayerData)
        pRecords = pPlayerData->tRecords;
    if (pRecords)
    {
        D2UnitStrc* pItem = *ppItem;
        {
            void* pFound = nullptr;
            bool bChecked = false;
            if (ITEMS_CheckItemFlag(pItem, 0x4000000))
            {
                Runeword_14022C850* pRuneword = sub_000000014022C850(pItem, 0);
                if (pRuneword)
                {
                    pFound = sub_000000014029BE40(pRecords, 2, pRuneword->wId);
                    bChecked = true;
                }
            }
            else
            {
                D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem);
                if (pItemData)
                {
                    if (pItemData->dwQualityNo == 7)
                    {
                        pFound = sub_000000014029BE40(pRecords, 1, pItemData->dwFileIndex);
                        bChecked = true;
                    }
                    else if (pItemData->dwQualityNo == 5)
                    {
                        pFound = sub_000000014029BE40(pRecords, 0, pItemData->dwFileIndex);
                        bChecked = true;
                    }
                }
            }
            if (bChecked && pFound)
                return;
        }
    }
    ppList[(*pCount)++] = PLAYER_GetEntry(pPlayer)->pValue;
}
