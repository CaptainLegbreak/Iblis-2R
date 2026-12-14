#include "D2Assert.h"

struct Unit
{
    int nUnitType;                          // 0x00
    int nClassId;                           // 0x04
    int id;                                 // 0x08
};

Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
int sub_0000000140116700(int nUnitId);   // 0x0000000140116700
int sub_0000000140132FE0(int nA, int nB, int nFlags);   // 0x0000000140132FE0

static inline int GetUnitId_140116DC0(Unit* pUnit)
{
    return !pUnit ? -1 : pUnit->id;
}

// 0x0000000140116DC0
int sub_0000000140116DC0(Unit* pUnit)
{
    int nId = sub_0000000140116700(GetUnitId_140116DC0(pUnit));
    int nPlayerId = GetUnitId_140116DC0(sub_0000000140073B10(g_PlayerIndex));
    D2_ASSERT(nPlayerId != -1);
    if (nId != -1)
        return sub_0000000140132FE0(nId, nPlayerId, 8);
    return 1;
}
