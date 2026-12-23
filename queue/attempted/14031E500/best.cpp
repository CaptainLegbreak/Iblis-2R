#include "D2Assert.h"

// After Iblis-Codex's D2GAME_RechargeItem (1.14d 0x0055FE80, Source/D2Game/ITEMS/ItemMode.cpp).

struct D2ClientStrc;

struct D2StatListStrc
{
    char _unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};

struct D2StatStrc
{
    unsigned short nLayer;                  // 0x00
    unsigned short nStat;                   // 0x02
    int nValue;                             // 0x04
};

struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x10 - 0x04];
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char _unk0x18[0x88 - 0x18];
    D2StatListStrc* pStatListEx;            // 0x88
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
};

struct D2DataTablesStrc
{
    char _unk0x00[0x14F0];
    int nStuff;                             // 0x14F0
    int nShiftedStuff;                      // 0x14F4
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

int sub_0000000140256420(D2StatListStrc* pStatList, int nStatId, D2StatStrc* pBuffer, int nBufferSize);   // 0x0000000140256420
void sub_00000001402CD510(D2UnitStrc* pItem, int nSkillId, int nSkillLevel, int nCharges);   // 0x00000001402CD510
void sub_000000014035D530(D2ClientStrc* pClient, D2UnitStrc* pItem, unsigned int nOwnerId, int nStat, int nValue, unsigned short nLayer);   // 0x000000014035D530

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2ClientStrc* UnitGetClient(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 0)
    {
        return nullptr;
    }
    return pUnit->pPlayerData->pClient;
}

inline int STATLIST_CopyStats(D2UnitStrc* pUnit, int nStatId, D2StatStrc* pBuffer, int nBufferSize)
{
    D2StatListStrc* pStatList = pUnit->pStatListEx;
    int nCount = 0;
    if (pStatList)
    {
        if (pStatList->dwFlags < 0)
        {
            nCount = sub_0000000140256420(pStatList, nStatId, pBuffer, nBufferSize);
        }
    }
    return nCount;
}

// 0x000000014031E500
int D2GAME_RechargeItem(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    if (!pGame || !pItem || pItem->dwUnitType != 4)
    {
        return 0;
    }

    D2ClientStrc* pClient = 0;
    if (pUnit && pUnit->dwUnitType == 0)
    {
        pClient = UnitGetClient(pUnit);
    }

    D2StatStrc stats[64];
    const int nStats = STATLIST_CopyStats(pItem, 204, stats, 64);
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(pGame->nDataSet);
    int bRecharged = 0;
    for (int i = 0; i < nStats; ++i)
    {
        const D2StatStrc* pStat = &stats[i];
        const int nSkillId = pStat->nLayer >> pDataTables->nStuff;
        const int nSkillLevel = pStat->nLayer & pDataTables->nShiftedStuff;
        const int nValue = pStat->nValue >> 8;
        if ((pStat->nValue & 0xFF) < nValue)
        {
            sub_00000001402CD510(pItem, nSkillId, nSkillLevel, nValue);

            bRecharged = 1;
            if (pClient)
            {
                sub_000000014035D530(pClient, pItem, 1, 204,
                    (nValue & 0xFF) + (nValue << 8),
                    (nSkillLevel & pDataTables->nShiftedStuff) + (nSkillId << pDataTables->nStuff));
            }
        }
    }

    return bRecharged;
}
