#include "D2Assert.h"

struct StatesTxt_000000014018BCA0
{
    char aUnk00[0x20];
    unsigned char nColorPri;                // 0x20
    unsigned char nColorShift;              // 0x21
    unsigned char nLightR;                  // 0x22
    unsigned char nLightG;                  // 0x23
    unsigned char nLightB;                  // 0x24
    char aUnk25[0x44 - 0x25];
};
struct StatesTable_000000014018BCA0
{
    char aUnk000[0x290];
    StatesTxt_000000014018BCA0* pRecords;   // 0x2C8
    unsigned long long nRecords;            // 0x2D0
};
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Light_000000014018BCA0
{
    char aUnk00[0x25];
    unsigned char nRed;                     // 0x25
    unsigned char nGreen;                   // 0x26
    unsigned char nBlue;                    // 0x27
};
struct D2UnitStrc
{
    char aUnk000[0xA8];
    Light_000000014018BCA0* pLight;         // 0xA8
    char aUnk0B0[0x4];
    int nColorShift;                        // 0xB4
    char aUnk0B8[0x1BD - 0xB8];
    unsigned char tableIndex;               // 0x1BD
};
struct Unit;
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(int);   // 0x000000014006B290
unsigned int sub_0000000140255660(D2UnitStrc* pUnit, int nState);   // 0x0000000140255660

__forceinline StatesTable_000000014018BCA0* GetStatesTable_000000014018BCA0(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return (StatesTable_000000014018BCA0*)g_aDataTables[nVersion].pDataTables;
}

__forceinline StatesTxt_000000014018BCA0* GetStatesTxt_000000014018BCA0(unsigned char nVersion, int nState)
{
    StatesTable_000000014018BCA0* pTable = GetStatesTable_000000014018BCA0(nVersion);
    if (nState < 0 || (unsigned long long)nState >= pTable->nRecords)
        return nullptr;
    return &pTable->pRecords[nState];
}

// Picks the active state with the highest colour priority and applies its colour shift to the unit; for the local
// player it also sets the light colour from that state (white when no state wins).
// 0x000000014018BCA0
void sub_000000014018BCA0(D2UnitStrc* pUnit)
{
    const unsigned char nVersion = pUnit ? pUnit->tableIndex : 0;
    int nState = 0;
    unsigned char nBestPri = 0;
    int nBest = -1;
    for (; nState < (int)GetStatesTable_000000014018BCA0(nVersion)->nRecords; ++nState)
    {
        StatesTxt_000000014018BCA0* pTxt = GetStatesTxt_000000014018BCA0(nVersion, nState);
        if (pTxt && sub_0000000140255660(pUnit, nState) && pTxt->nColorPri > nBestPri)
        {
            nBest = nState;
            nBestPri = pTxt->nColorPri;
        }
    }

    if (nBest > 0)
    {
        StatesTxt_000000014018BCA0* pTxt = GetStatesTxt_000000014018BCA0(nVersion, nBest);
        if (!pTxt)
            return;
        const int nPlayerIndex = g_PlayerIndex;
        pUnit->nColorShift = pTxt->nColorShift;
        if (pUnit == (D2UnitStrc*)sub_000000014006B290(nPlayerIndex))
        {
            Light_000000014018BCA0* pLight = pUnit->pLight;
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
        if (pUnit == (D2UnitStrc*)sub_000000014006B290(nPlayerIndex))
        {
            Light_000000014018BCA0* pLight = pUnit->pLight;
            if (pLight)
            {
                pLight->nRed = 0xFF;
                pLight->nGreen = 0xFF;
                pLight->nBlue = 0xFF;
            }
        }
    }
}
