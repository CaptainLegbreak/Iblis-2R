#include "D2Assert.h"
// Tests whether a monster of the given class can stand at a position: for five base classes it checks the collision mask
// at a class-specific offset from the position, every other class is always allowed.
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc* p, int x, int y);   // 0x000000014029DA80
unsigned short COLLISION_CheckCollisionMaskWithAdjacentCells(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x00000001402AB7E0
struct Record_14006CAE0{char beforeBase[0x32];short baseId;char rest[0x1FC-0x34];};
Record_14006CAE0* sub_000000014006CAE0(unsigned char, int);   // 0x000000014006CAE0
struct Tables{char before[0xF98];int monsterCount;};
struct D2DataTablesSlotStrc{Tables* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline int MonsterCount(unsigned char v)
{
    D2_ASSERT(v >= 1 && v <= 3);
    return g_aDataTables[v].pDataTables->monsterCount;
}

inline int GetBaseId(unsigned char nVersion, int nClassId)
{
    int nBase = nClassId;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(nVersion, nClassId);
    if (pRecord)
        nBase = pRecord->baseId;
    if (nBase < 0 || nBase >= MonsterCount(nVersion))
        return -1;
    return nBase;
}

inline int IsSpotFree(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask)
{
    D2ActiveRoomStrc* pTarget = sub_000000014029DA80(pRoom, nX, nY);
    if (!pTarget)
        return 0;
    if (COLLISION_CheckCollisionMaskWithAdjacentCells(pTarget, nX, nY, nMask))
        return 0;
    return 1;
}

// 0x00000001404935D0
int sub_00000001404935D0(unsigned char nVersion, int nClassId, D2ActiveRoomStrc* pRoom, int nX, int nY, int bSkip)
{
    D2ActiveRoomStrc* pTarget;
    int nMask;
    switch ((short)GetBaseId(nVersion, nClassId))
    {
    case 206:
        nMask = 0x3C01;
        pTarget = sub_000000014029DA80(pRoom, nX, nY + 3);
        if (!pTarget)
            return 0;
        if (COLLISION_CheckCollisionMaskWithAdjacentCells(pTarget, nX, nY + 3, nMask))
            return 0;
        break;
    case 228:
        nMask = 0x3C01;
        pTarget = sub_000000014029DA80(pRoom, nX, nY + 2);
        if (!pTarget)
            return 0;
        if (COLLISION_CheckCollisionMaskWithAdjacentCells(pTarget, nX, nY + 2, nMask))
            return 0;
        break;
    case 298:
        if (bSkip)
            break;
        nMask = 0x3C01;
        pTarget = sub_000000014029DA80(pRoom, nX, nY);
        if (!pTarget)
            return 0;
        if (COLLISION_CheckCollisionMaskWithAdjacentCells(pTarget, nX, nY, nMask))
            return 0;
        break;
    case 334:
        nX -= 2;
        nY -= 2;
        nMask = 0x1C0;
        pTarget = sub_000000014029DA80(pRoom, nX, nY);
        if (!pTarget)
            return 0;
        if (COLLISION_CheckCollisionMaskWithAdjacentCells(pTarget, nX, nY, nMask))
            return 0;
        break;
    case 528:
        nMask = 0x3C01;
        pTarget = sub_000000014029DA80(pRoom, nX + 2, nY + 4);
        if (!pTarget)
            return 0;
        if (COLLISION_CheckCollisionMaskWithAdjacentCells(pTarget, nX + 2, nY + 4, nMask))
            return 0;
        break;
    }
    return 1;
}
