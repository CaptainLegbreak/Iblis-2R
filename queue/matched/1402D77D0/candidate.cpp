struct sub_0000000140127A60_Entry
{
    char _00[0x24];
    unsigned char nFlags;
};

sub_0000000140127A60_Entry* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
// iblis: differs the context is the unit's table version byte

struct MissileData_1402D77D0
{
    char unk0x00[0x20];
    int nTargetX;                           // 0x20
    int nTargetY;                           // 0x24
};

struct Unit_1402D77D0
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x08];
    MissileData_1402D77D0* pMissileData;    // 0x10
    char unk0x18[0x1BD - 0x18];
    unsigned char nVersion;                 // 0x1BD
};

struct Target_1402D77D0
{
    int nX;                                 // 0x00
    char unk0x04[0x04];
    int nY;                                 // 0x08
};

// Stores the target on a missile whose record has flag 1; with no target, marks it as none (-1).
// 0x00000001402D77D0
void sub_00000001402D77D0(Unit_1402D77D0* pUnit, const Target_1402D77D0* pTarget)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return;
    sub_0000000140127A60_Entry* pRecord = sub_00000001400DD730(pUnit->nVersion, pUnit->dwClassId);
    if (!pRecord || !(pRecord->nFlags & 1))
        return;
    MissileData_1402D77D0* pMissileData = pUnit->pMissileData;
    if (!pMissileData)
        return;
    if (pTarget)
    {
        pMissileData->nTargetX = pTarget->nX;
        pMissileData->nTargetY = pTarget->nY;
    }
    else
    {
        pMissileData->nTargetY = -1;
    }
}
