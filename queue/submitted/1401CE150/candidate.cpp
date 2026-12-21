#include "D2Assert.h"

struct StatesTxt_00000001401CE150
{
    char aUnk00[0x20];
    unsigned char nColorPri;                // 0x20
    unsigned char nColorShift;              // 0x21
    unsigned char nLightR;                  // 0x22
    unsigned char nLightG;                  // 0x23
    unsigned char nLightB;                  // 0x24
    char aUnk25[0x44 - 0x25];
};
struct StatesTable_00000001401CE150
{
    char aUnk000[0x2C8];
    StatesTxt_00000001401CE150* pRecords;   // 0x2C8
    unsigned long long nRecords;            // 0x2D0
};
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Light_00000001401CE150
{
    char aUnk00[0x25];
    unsigned char nRed;                     // 0x25
    unsigned char nGreen;                   // 0x26
    unsigned char nBlue;                    // 0x27
};
struct D2UnitStrc
{
    char aUnk000[0xA8];
    Light_00000001401CE150* pLight;         // 0xA8
    char aUnk0B0[0x4];
    int nColorShift;                        // 0xB4
    char aUnk0B8[0x1BD - 0xB8];
    unsigned char tableIndex;               // 0x1BD
};
struct Unit;
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nState);   // 0x000000014029D380

__forceinline StatesTable_00000001401CE150* GetStatesTable_00000001401CE150(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return (StatesTable_00000001401CE150*)g_aDataTables[nVersion].pDataTables;
}

__forceinline StatesTxt_00000001401CE150* GetStatesTxt_00000001401CE150(unsigned char nVersion, int nState)
{
    StatesTable_00000001401CE150* pTable = GetStatesTable_00000001401CE150(nVersion);
    if (nState < 0 || (unsigned long long)nState >= pTable->nRecords)
        return nullptr;
    return &pTable->pRecords[nState];
}

// Picks the active state with the highest colour priority and applies its colour shift to the unit; for the local
// player it also sets the light colour from that state (white when no state wins).
// 0x00000001401CE150
void sub_00000001401CE150(D2UnitStrc* pUnit)
{
    const unsigned char nVersion = pUnit ? pUnit->tableIndex : 0;
    int nState = 0;
    unsigned char nBestPri = 0;
    int nBest = -1;
    for (; nState < (int)GetStatesTable_00000001401CE150(nVersion)->nRecords; ++nState)
    {
        StatesTxt_00000001401CE150* pTxt = GetStatesTxt_00000001401CE150(nVersion, nState);
        if (pTxt && sub_000000014029D380(pUnit, nState) && pTxt->nColorPri > nBestPri)
        {
            nBest = nState;
            nBestPri = pTxt->nColorPri;
        }
    }

    if (nBest > 0)
    {
        StatesTxt_00000001401CE150* pTxt = GetStatesTxt_00000001401CE150(nVersion, nBest);
        if (!pTxt)
            return;
        const int nPlayerIndex = g_PlayerIndex;
        pUnit->nColorShift = pTxt->nColorShift;
        if (pUnit == (D2UnitStrc*)sub_0000000140073B10(nPlayerIndex))
        {
            Light_00000001401CE150* pLight = pUnit->pLight;
            if (pLight)
            {
                unsigned char nBlue = pTxt->nLightB;
                unsigned char nGreen = pTxt->nLightG;
                unsigned char nRed = pTxt->nLightR;
                pLight->nRed = nRed;
                pLight->nGreen = nGreen;
                pLight->nBlue = nBlue;
            }
        }
    }
    else
    {
        const int nPlayerIndex = g_PlayerIndex;
        pUnit->nColorShift = 0;
        if (pUnit == (D2UnitStrc*)sub_0000000140073B10(nPlayerIndex))
        {
            Light_00000001401CE150* pLight = pUnit->pLight;
            if (pLight)
            {
                pLight->nRed = 0xFF;
                pLight->nGreen = 0xFF;
                pLight->nBlue = 0xFF;
            }
        }
    }
}
