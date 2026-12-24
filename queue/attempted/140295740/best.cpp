struct MissileData_140295740
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x1C
};

struct Unit_140295740
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x08 - 0x04];
    int dwUnitId;                           // 0x08
    char unk0x0C[0x10 - 0x0C];
    MissileData_140295740* pMissileData;    // 0x10
    char unk0x18[0x1BD - 0x18];
    unsigned char nVersion;                 // 0x1BD
};

void sub_000000014020E3E0(unsigned char nVersion, Unit_140295740* pUnit, int nStat, int nValue, short nLayer);   // 0x000000014020E3E0

// Records the source unit's id and type in stats 0x162 and 0x161 on pUnit; a missile source gets flag 8.
// 0x0000000140295740
void sub_0000000140295740(Unit_140295740* pUnit, Unit_140295740* pSource)
{
    if (!pSource)
        return;
    unsigned char nVersion = pSource->nVersion;
    if (pUnit)
    {
        sub_000000014020E3E0(nVersion, pUnit, 0x162, pSource->dwUnitId, 0);
        sub_000000014020E3E0(nVersion, pUnit, 0x161, pSource->dwUnitType, 0);
        if (pSource->dwUnitType == 3 && pSource->pMissileData)
            pSource->pMissileData->nFlags |= 8;
    }
    else
    {
        if (pSource->dwUnitType == 3 && pSource->pMissileData)
            pSource->pMissileData->nFlags |= 8;
    }
}
