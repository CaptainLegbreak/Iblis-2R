#include "D2Assert.h"
struct D2UnitStrc
{
    char _unk0x00[0x08];
    unsigned int dwUnitId;              // 0x08
    char _unk0x0C[0x14C];
    D2UnitStrc* pListNext;              // 0x158
};
struct D2GameStrc;

D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x0000000140377260

struct Context_140358D10
{
    char _unk0x00[0x08];
    unsigned int nPlayerGUID;           // 0x08
    D2GameStrc* pGame;                  // 0x10
    char aData[0x10];                   // 0x18
};

void sub_000000014034FE60(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pData, bool bFlag);   // 0x000000014034FE60

// Finds the context's player by GUID and, when *pbEnabled is set, hands it the context's data.
// 0x0000000140358D10
void sub_0000000140358D10(Context_140358D10* pContext, const bool* pbEnabled)
{
    D2GameStrc* pGame = pContext->pGame;
    bool bEnabled = *pbEnabled;
    unsigned int nGUID = pContext->nPlayerGUID;
    D2_ASSERT(pGame);

    D2UnitStrc** ppBucket = sub_0000000140377260(0, pGame, nGUID);
    if (!ppBucket)
        return;

    for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->dwUnitId == nGUID)
        {
            if (bEnabled)
                sub_000000014034FE60(pGame, pUnit, pContext->aData, true);
            return;
        }
    }
}
