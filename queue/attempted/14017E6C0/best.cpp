// NPCMENU_GetTradeCostText (Iblis-Codex 0x004B2AD0, Source/D2Client/UI/npcmenu.cpp): the price line of an item in a
// trade, identify or repair screen. Writes the cost and appends its text, returns whether there is one.
#include <cstring>
#include "D2Assert.h"

struct D2ItemDataStrc
{
    char pad00[0x18];
    unsigned int dwItemFlags;               // 0x18
};

struct Unit
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    char pad08[0x10 - 0x08];
    D2ItemDataStrc* pItemData;              // 0x10
    char pad18[0x1BD - 0x18];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_14025BCE0
{
    char pad000[0x12E];
    short wType;                            // 0x12E
    char pad130[0x13A - 0x130];
    unsigned char nQuest;                   // 0x13A
};

struct Buffer_140178B50
{
    unsigned char* pData;                   // 0x00
};

extern Buffer_140178B50* g_0000000141EDAF78;   // 0x0000000141EDAF78
extern int g_0000000141EDB008;   // 0x0000000141EDB008
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern void* g_00000001419F0968;   // 0x00000001419F0968

int ITEMS_GetItemType(Unit* pItem);   // 0x000000014026E6D0
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
Unit* sub_0000000140172100();   // 0x0000000140172100
bool sub_0000000140174C00(Unit* pItem);   // 0x0000000140174C00
unsigned char sub_0000000140082F30();   // 0x0000000140082F30
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
int sub_0000000140270D30(Unit* pPlayer, Unit* pItem, unsigned char nDifficulty, Buffer_140178B50* pQuestFlags, int nVendorId, int nMode);   // 0x0000000140270D30
int sub_0000000140273F30(Unit* pItem);   // 0x0000000140273F30
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
char* sub_000000014009D100(char* text, int color);   // 0x000000014009D100
int sub_0000000140183B50(char* szBuffer, const char* szFormat, ...);   // 0x0000000140183B50

// The helpers defined inline have no call here: the link inlined them.
inline unsigned int ITEMS_CheckItemFlag(Unit* pItem, unsigned int nFlag)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & nFlag;
    return 0;
}

// ITEMS_IsNotQuestItem (0x140273F30)
inline int ITEMS_IsNotQuestItem(Unit* pItem)
{
    if (ITEMS_CheckItemFlag(pItem, 0x1000))
        return 0;
    Record_14025BCE0* pTxt = sub_000000014025BCE0(pItem ? pItem->nDataSet : 0, pItem ? pItem->dwClassId : -1);
    D2_ASSERT(pTxt);
    if (pTxt->nQuest >= 1 || pTxt->wType == 0x27)
        return 0;
    return 1;
}

inline int QUESTRECORD_GetQuestState(Buffer_140178B50* pQuestRecord, int nQuest, int nState)
{
    D2_ASSERT(pQuestRecord);
    const int nBit = nQuest * 16 + nState;
    return (pQuestRecord->pData[nBit >> 3] >> (nBit & 7)) & 1;
}

inline const char* D2LANG_GetStringFromTblIndex(unsigned short wKey)
{
    return (const char*)sub_00000001404C3B50(wKey, g_00000001419F0968);
}

inline void Append(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nDestLength = strlen(szDest);
    unsigned long long nRoom = nSize > nDestLength ? nSize - nDestLength : 0;
    char* pEnd = szDest + nDestLength;
    unsigned long long nSourceLength = strlen(szSource);
    if (nRoom)
    {
        unsigned long long nCopy = nSourceLength < nRoom - 1 ? nSourceLength : nRoom - 1;
        memcpy(pEnd, szSource, nCopy);
        pEnd[nCopy] = 0;
    }
}

// The cost of a trade with the vendor: the arguments are made from the last to the first.
__forceinline int NPCMENU_GetTransactionCost(Unit* pItem, int nVendorId, int nMode)
{
    Buffer_140178B50* pQuestFlags = g_0000000141EDAF78;
    const unsigned char nDifficulty = sub_0000000140082F30();
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    return sub_0000000140270D30(pPlayer, pItem, nDifficulty, pQuestFlags, nVendorId, nMode);
}

// 0x000000014017E6C0
int sub_000000014017E6C0(Unit* pItem, int bService, int* pCost, char* pText, bool bSellMode)
{
    *pCost = 0;
    if (!pItem)
        return 0;
    if (ITEMS_GetItemType(pItem) == 4)
        return 0;

    int nStringId = 0;
    if (bService)
    {
        const unsigned char nDataSet = pItem->nDataSet;
        const unsigned int nClassId = pItem->dwClassId;
        if (!sub_0000000140172100())
            return 0;
        Unit* pNpc = sub_0000000140172100();
        const unsigned int nNpcClass = !pNpc ? -1 : pNpc->dwClassId;
        sub_000000014025BCE0(nDataSet, nClassId);
        switch (nNpcClass)
        {
        case 0xF4:
        case 0xF5:
        case 0x109:
            if (ITEMS_CheckItemFlag(pItem, 0x10))
            {
                *(short*)pText = 0;
                return 1;
            }
            *pCost = QUESTRECORD_GetQuestState(g_0000000141EDAF78, 4, 0) ? 0 : 100;
            nStringId = 0xD04;
            break;

        case 0x9A:
        case 0xB2:
        case 0xFD:
        case 0x101:
        case 0x1FF:
            if (bSellMode)
            {
                if (!ITEMS_CheckItemFlag(pItem, 0x10))
                {
                    sub_0000000140BC5F20(pText, 1024, D2LANG_GetStringFromTblIndex(0xFB6));
                    sub_000000014009D100(pText, 1);
                    return 1;
                }
                if (!sub_0000000140174C00(pItem))
                    return 0;
                Unit* pVendor = sub_0000000140172100();
                *pCost = NPCMENU_GetTransactionCost(pItem, !pVendor ? -1 : pVendor->dwClassId, 3);
                nStringId = 0xD02;
                break;
            }
            if (!sub_0000000140273F30(pItem))
                return 0;
            {
                Unit* pVendor = sub_0000000140172100();
                *pCost = NPCMENU_GetTransactionCost(pItem, !pVendor ? -1 : pVendor->dwClassId, 1);
                nStringId = 0xD03;
            }
            break;

        case 0x93:
        case 0x94:
        case 0xB1:
        case 0xC7:
        case 0xCA:
        case 0xF6:
        case 0xFC:
        case 0xFE:
        case 0xFF:
        case 0x195:
        case 0x200:
        case 0x201:
        case 0x202:
        {
            if (!ITEMS_IsNotQuestItem(pItem))
                return 0;
            Unit* pVendor = sub_0000000140172100();
            *pCost = NPCMENU_GetTransactionCost(pItem, !pVendor ? -1 : pVendor->dwClassId, 1);
            nStringId = 0xD03;
            break;
        }
        }
    }
    else
    {
        int nType = 0;
        if (g_0000000141EDB008)
            nType = 2;
        Unit* pVendor = sub_0000000140172100();
        const int nVendorId = !pVendor ? -1 : pVendor->dwClassId;
        *pCost = NPCMENU_GetTransactionCost(pItem, nVendorId, nType);
        nStringId = 0xD01;
    }

    if (!nStringId)
        return 0;
    const char* szFormat = D2LANG_GetStringFromTblIndex(nStringId);
    if (strlen(szFormat) + 10 > 1024)
        return 0;
    char szCost[1024];
    sub_0000000140183B50(szCost, szFormat, *pCost);
    Append(pText, 1024, szCost);
    return 1;
}
