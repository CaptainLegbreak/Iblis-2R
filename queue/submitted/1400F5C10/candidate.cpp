#include "D2Assert.h"

struct Unit
{
    int nUnitType;                          // 0x00
    int nClassId;                           // 0x04
    int id;                                 // 0x08
};

Unit* sub_000000014006B290(int);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314
struct OwnerRecord_1400F5790
{
    char unk0x00[0x0C];
    int nOwnerId;                           // 0x0C
};
OwnerRecord_1400F5790* sub_00000001400F5790(int nUnitId);   // 0x00000001400F5790
inline int CLIENT_GetOwnerId(int nUnitId)
{
    OwnerRecord_1400F5790* pRecord = sub_00000001400F5790(nUnitId);
    return pRecord ? pRecord->nOwnerId : -1;
}
struct Relation_140111770
{
    int unk0x00;
    int nFlags;                             // 0x04
};
Relation_140111770* sub_0000000140111770(int nOwner, int nOther);   // 0x0000000140111770
// iblis: differs the same parameters, under the types this unit uses
inline int CLIENT_CheckRelation(int nOwner, int nOther, int nMask)
{
    Relation_140111770* pRelation = sub_0000000140111770(nOwner, nOther);
    return pRelation ? pRelation->nFlags & nMask : 0;
}

static inline int GetUnitId_1400F5C10(Unit* pUnit)
{
    return !pUnit ? -1 : pUnit->id;
}

// 0x00000001400F5C10
int sub_00000001400F5C10(Unit* pUnit)
{
    int nId = CLIENT_GetOwnerId(GetUnitId_1400F5C10(pUnit));
    int nPlayerId = GetUnitId_1400F5C10(sub_000000014006B290(g_PlayerIndex));
    D2_ASSERT(nPlayerId != -1);
    if (nId != -1)
        return CLIENT_CheckRelation(nId, nPlayerId, 8);
    return 1;
}
