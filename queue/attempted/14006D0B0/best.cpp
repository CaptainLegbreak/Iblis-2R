
struct D2UnitStrc
{
    int dwUnitType;                             // 0x00
    int dwClassId;                              // 0x04
    int dwUnitId;                               // 0x08
    int mode;                             // 0x0C
    char unk0x10[0xE8 - 0x10];
    int nOwnerType;                            // 0xE8
    int nOwnerId;                            // 0xEC
    char unk0xF0[0x124 - 0xF0];
    unsigned int dwFlagEx;                       // 0x124
    unsigned int secondaryFlags;                      // 0x128
    char unk0x12C[0x1BD - 0x12C];
    unsigned char nVersion;                     // 0x1BD
};
struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                               // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                  // 0x18
};
struct Linked_140067150
{
    char unk0x00[4];
    unsigned char b4;                           // 0x04
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
Linked_140067150* sub_0000000140067150(unsigned char nVersion, int nIndex);   // 0x0000000140067150
int sub_00000001400D23B0(int nUnitId, int nOtherId);   // 0x00000001400D23B0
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
    char unk0x00[4];
    unsigned int dwFlags;                       // 0x04
};
Relation_140111770* sub_0000000140111770(int nOwner, int nOther);   // 0x0000000140111770
inline int CheckRelationFlag(int nOwner, int nOther, int nFlag)
{
    Relation_140111770* pRelation = sub_0000000140111770(nOwner, nOther);
    if (!pRelation) return 0; return pRelation->dwFlags & nFlag;
}
int sub_000000014020FD60(D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x000000014020FD60
int sub_000000014006D390(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nValue);   // 0x000000014006D390

// DUNGEON_IsRoomInTown (Dungeon.cpp)
inline bool DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return false;
    switch (pRoom->data->pLevel->nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    }
    return false;
}

inline int CUNIT_IsDeadOrDying(D2UnitStrc* pUnit)
{
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    return pUnit->mode == 0 || pUnit->mode == 0x11;
}

// MONSTERREGION_CheckMonStats2Flag
inline int CheckMonStats2Flag(unsigned char nVersion, int nClassId, int nFlag)
{
    Linked_140067150* pRecord = sub_0000000140067150(nVersion, nClassId);
    if (!pRecord)
        return 0;
    return pRecord->b4 & (1 << nFlag);
}

__forceinline void Resolve(int& nType, int& nId) { const int n = CLIENT_GetOwnerId(nId); if (n != -1) { nType = 0; nId = n; } }
__forceinline void Resolve2(int* pType, int* pId) { const int n = CLIENT_GetOwnerId(*pId); if (n != -1) { *pType = 0; *pId = n; } }
// Whether a unit may attack another (CUNIT_IsHostileTo, 0x00465C60 in 1.14d).
// 0x000000014006D0B0
int sub_000000014006D0B0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nValue)
{
    int nUnitType; int nUnitId; if (!pUnit) { nUnitType = 6; nUnitId = -1; } else { nUnitType = pUnit->dwUnitType; nUnitId = pUnit->dwUnitId; }
    int nOtherType; int nOtherId; if (!pTarget) { nOtherType = 6; nOtherId = -1; } else { nOtherType = pTarget->dwUnitType; nOtherId = pTarget->dwUnitId; }
    const unsigned char nVersion = !pUnit ? 0 : pUnit->nVersion;

    if (DUNGEON_IsRoomInTown(UNITS_GetRoom(pUnit)))
    {
        if (pTarget && pTarget->dwUnitType == 0 && CUNIT_IsDeadOrDying(pTarget) && !sub_00000001400D23B0(nUnitId, pTarget->dwUnitId))
            return 0;
        if (pUnit && pUnit->dwUnitType == 0 && pTarget && pTarget->dwUnitType == 1
            && CLIENT_GetOwnerId(pTarget->dwUnitId) != -1 && !sub_000000014006D390(pUnit, pTarget, nValue))
            return 0;
        return 1;
    }

    if (nUnitType == 1)
    {
        const int n = CLIENT_GetOwnerId(nUnitId); if (n != -1) { nUnitType = 0; nUnitId = n; }
        if (pUnit && (pUnit->secondaryFlags & 0x400) && !pTarget->nOwnerType)
        {
            nUnitId = pUnit->nOwnerId; nUnitType = 0;
        }
    }
    if (nOtherType == 1)
    {
        const int n = CLIENT_GetOwnerId(nOtherId); if (n != -1) { nOtherType = 0; nOtherId = n; }
        if (pTarget && (pTarget->secondaryFlags & 0x400) && !pTarget->nOwnerType)
        {
            nOtherId = pTarget->nOwnerId;
            nOtherType = 0;
        }
    }
    if (nUnitType == nOtherType && nUnitId == nOtherId)
        return 0;
    if (nUnitType == 0 && nOtherType == 0)
    {
        if (pTarget && pTarget->dwUnitType == 0 && CUNIT_IsDeadOrDying(pTarget) && sub_00000001400D23B0(nUnitId, pTarget->dwUnitId))
            return 1;
        return CheckRelationFlag(nUnitId, nOtherId, 8);
    }
    if (nOtherType == 1)
    {
        if (CheckMonStats2Flag(nVersion, !pTarget ? -1 : pTarget->dwClassId, 4))
            return 1;
        if (CheckMonStats2Flag(nVersion, !pTarget ? -1 : pTarget->dwClassId, 5))
            return 0;
    }
    if (nUnitType == 0 && (nOtherType == 4 || nOtherType == 2))
        return 1;
    return !sub_000000014020FD60(pUnit, pTarget);
}
