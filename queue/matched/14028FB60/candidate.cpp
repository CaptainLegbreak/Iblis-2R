struct sub_0000000140106CE0_Entry
{
    char _00[0x24];
    unsigned char nFlags;
};

sub_0000000140106CE0_Entry* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
// iblis: differs the context is the unit's table version byte

struct MissileData_14028FB60
{
    char unk0x00[0x20];
    int nTargetX;                           // 0x20
    int nTargetY;                           // 0x24
};

struct Unit_14028FB60
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x08];
    MissileData_14028FB60* pMissileData;    // 0x10
    char unk0x18[0x1BD - 0x18];
    unsigned char nVersion;                 // 0x1BD
};

struct Target_14028FB60
{
    int nX;                                 // 0x00
    char unk0x04[0x04];
    int nY;                                 // 0x08
};

// True when the missile (its record has flag 1) is already aimed at the given target.
// 0x000000014028FB60
int sub_000000014028FB60(Unit_14028FB60* pUnit, const Target_14028FB60* pTarget)
{
    if (!pUnit || !pTarget || pUnit->dwUnitType != 3)
        return 0;
    sub_0000000140106CE0_Entry* pRecord = sub_00000001400C5F30(pUnit->nVersion, pUnit->dwClassId);
    if (!pRecord || !(pRecord->nFlags & 1))
        return 0;
    MissileData_14028FB60* pMissileData = pUnit->pMissileData;
    if (!pMissileData)
        return 0;
    if (pMissileData->nTargetX == pTarget->nX && pMissileData->nTargetY == pTarget->nY)
        return 1;
    return 0;
}
