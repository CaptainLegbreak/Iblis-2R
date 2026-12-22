#include "D2Assert.h"

struct D2GameStrc;
struct D2PlayerDataStrc
{
    char pad000[0x381];
    unsigned char bPending;             // 0x381
};
struct D2UnitStrc
{
    int dwUnitType;                     // 0x00
    char pad04[0x38 - 0x04];
    D2PlayerDataStrc* pPlayerData;      // 0x38
};

int sub_000000014033DA50(D2GameStrc* pGame, D2UnitStrc* pUnit, int nArg3, int nArg4, int* pFirst, int* pSecond);   // 0x000000014033DA50
int sub_000000014033EB10(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFirst, int nSecond, int nArg5, unsigned char nArg6);   // 0x000000014033EB10
void sub_000000014033B9A0(D2UnitStrc* pUnit, D2PlayerDataStrc* pPlayerData);   // 0x000000014033B9A0

// Runs the two checks for a player message and, when both pass and the player had a pending step, finishes it;
// a failed check clears the pending flag and returns its error.
// 0x000000014033EE50
int sub_000000014033EE50(D2GameStrc* pGame, D2UnitStrc* pUnit, int nArg3, int nArg4, int nArg5, unsigned char nArg6)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2PlayerDataStrc* pPlayerData = pUnit->pPlayerData;
    int nFirst;
    int nSecond;
    int nResult = sub_000000014033DA50(pGame, pUnit, nArg3, nArg4, &nFirst, &nSecond);
    if (!nResult)
    {
        unsigned char bPending = pPlayerData->bPending;
        nResult = sub_000000014033EB10(pGame, pUnit, nFirst, nSecond, nArg5, nArg6);
        if (!nResult)
        {
            if (bPending)
                sub_000000014033B9A0(pUnit, pPlayerData);
            return nResult;
        }
    }
    pPlayerData->bPending = 0;
    return nResult;
}
