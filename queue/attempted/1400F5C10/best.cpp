#include "D2Assert.h"

struct Unit
{
    int nUnitType;                          // 0x00
    int nClassId;                           // 0x04
    int id;                                 // 0x08
};

Unit* sub_000000014006B290(int);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314
int sub_00000001400F5790(int nUnitId);   // 0x00000001400F5790
int sub_0000000140111770(int nA, int nB, int nFlags);   // 0x0000000140111770

static inline int GetUnitId_1400F5C10(Unit* pUnit)
{
    return !pUnit ? -1 : pUnit->id;
}

// 0x00000001400F5C10
int sub_00000001400F5C10(Unit* pUnit)
{
    int nId = sub_00000001400F5790(GetUnitId_1400F5C10(pUnit));
    int nPlayerId = GetUnitId_1400F5C10(sub_000000014006B290(g_PlayerIndex));
    D2_ASSERT(nPlayerId != -1);
    if (nId != -1)
        return sub_0000000140111770(nId, nPlayerId, 8);
    return 1;
}
