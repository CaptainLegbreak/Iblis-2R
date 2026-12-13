struct sub_0000000140127A60_Entry
{
    char _00[0x24];
    unsigned char nFlags;
};

sub_0000000140127A60_Entry* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
// iblis: differs the context is the unit's table version byte

struct MissileData_1402D7840
{
    char unk0x00[0x20];
    int nTargetX;                           // 0x20
    int nTargetY;                           // 0x24
};

struct Unit_1402D7840
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x08];
    MissileData_1402D7840* pMissileData;    // 0x10
    char unk0x18[0x1BD - 0x18];
    unsigned char nVersion;                 // 0x1BD
};

struct Target_1402D7840
{
    int nX;                                 // 0x00
    char unk0x04[0x04];
    int nY;                                 // 0x08
};

// True when the missile (its record has flag 1) is already aimed at the given target.
// 0x00000001402D7840
int sub_00000001402D7840(Unit_1402D7840* pUnit, const Target_1402D7840* pTarget)
{
    if (!pUnit || !pTarget || pUnit->dwUnitType != 3)
        return 0;
    sub_0000000140127A60_Entry* pRecord = sub_00000001400DD730(pUnit->nVersion, pUnit->dwClassId);
    if (!pRecord || !(pRecord->nFlags & 1))
        return 0;
    MissileData_1402D7840* pMissileData = pUnit->pMissileData;
    if (!pMissileData)
        return 0;
    if (pMissileData->nTargetX == pTarget->nX && pMissileData->nTargetY == pTarget->nY)
        return 1;
    return 0;
}
