struct MissileData_1402DD4B0
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x1C
};

struct Unit_1402DD4B0
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x08 - 0x04];
    int dwUnitId;                           // 0x08
    char unk0x0C[0x10 - 0x0C];
    MissileData_1402DD4B0* pMissileData;    // 0x10
    char unk0x18[0x1BD - 0x18];
    unsigned char nVersion;                 // 0x1BD
};

void sub_0000000140254220(unsigned char nVersion, Unit_1402DD4B0* pUnit, int nStat, int nValue, short nLayer);   // 0x0000000140254220

// Records the source unit's id and type in stats 0x162 and 0x161 on pUnit; a missile source gets flag 8.
// 0x00000001402DD4B0
void sub_00000001402DD4B0(Unit_1402DD4B0* pUnit, Unit_1402DD4B0* pSource)
{
    if (!pSource)
        return;
    unsigned char nVersion = pSource->nVersion;
    if (pUnit)
    {
        sub_0000000140254220(nVersion, pUnit, 0x162, pSource->dwUnitId, 0);
        sub_0000000140254220(nVersion, pUnit, 0x161, pSource->dwUnitType, 0);
        if (pSource->dwUnitType == 3 && pSource->pMissileData)
            pSource->pMissileData->nFlags |= 8;
    }
    else
    {
        if (pSource->dwUnitType == 3 && pSource->pMissileData)
            pSource->pMissileData->nFlags |= 8;
    }
}
