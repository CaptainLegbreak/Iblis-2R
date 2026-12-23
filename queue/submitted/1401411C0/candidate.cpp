// A unit's hit sounds: the first by the kind of blow, the second by the weapon that struck.
struct D2MonStats2Txt
{
    char unk00[4];
    unsigned char nFlags4;
    unsigned char nFlags5;                       // 0x05
};
struct D2UnitStrc
{
    char unk000[0x1BD];
    unsigned char nVersion;                      // 0x1BD
};
D2MonStats2Txt* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
// iblis: differs the same object, seen through the types this unit names
int UNITSND_GetUnitSndClassId(D2UnitStrc* pUnit);   // 0x0000000140140DF0
int UNITSND_GetUnitSndType(D2UnitStrc* pUnit);   // 0x0000000140140E60
// iblis: differs the same object, seen through the types this unit names

static inline unsigned char UNIT_GetVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}
static inline int MONSTERS_TestStats2Flag(unsigned char nVersion, int nClassId)
{
    const D2MonStats2Txt* pStats = sub_000000014006CB50(nVersion, nClassId);
    if (!pStats)
        return 0;
    return pStats->nFlags5 & 0x20;
}

// 0x00000001401411C0
void UNITSND_GetHitSounds(D2UnitStrc* pUnit, int nHitClass, int bParam, int* pSound1, int* pSound2)
{
    const int nType = UNITSND_GetUnitSndType(pUnit);
    *pSound1 = 0;
    *pSound2 = 0;
    const unsigned char nVersion = UNIT_GetVersion(pUnit);
    if (nType == 1 && MONSTERS_TestStats2Flag(nVersion, UNITSND_GetUnitSndClassId(pUnit)))
        return;

    const int nHitClassHigh = nHitClass & 0xF0;
    switch (nHitClass & 0xF)
    {
    case 1: *pSound1 = 0x141; break;
    case 8: case 9: *pSound1 = 0x149; break;
    case 6: case 7: *pSound1 = 0x14F; break;
    case 2: case 3: case 4: case 5: *pSound1 = 0x155; break;
    case 10: case 11: *pSound1 = 0x15B; break;
    case 12: *pSound1 = 0x145; break;
    }

    switch (nHitClassHigh)
    {
    case 0x20:
        *pSound2 = *pSound1 ? 0x164 : 0x161;
        break;
    case 0x30:
        if (!*pSound1)
            *pSound2 = 0x167;
        else
        {
            if (nType == 0 && !bParam)
                break;
            if (nType == 1 && !bParam)
                break;
            *pSound2 = 0x16A;
        }
        break;
    case 0x40:
        *pSound2 = *pSound1 ? 0x174 : 0x170;
        break;
    case 0x50:
        if (*pSound1)
        {
            if (nType == 0 && !bParam)
                break;
            if (nType == 1 && !bParam)
                break;
        }
        *pSound2 = 0x178;
        break;
    case 0x10:
        if (*pSound1)
            *pSound2 = 0x17B;
        break;
    case 0x60:
        *pSound2 = 0x17E;
        break;
    case 0x70:
        *pSound2 = 0x18B;
        break;
    case 0x80:
        *pSound2 = 0x956;
        break;
    case 0xB0:
        *pSound2 = 0x187;
        break;
    case 0xC0:
        *pSound2 = *pSound1 ? 0x12DD : 0x12DA;
        break;
    case 0xD0:
        if (!*pSound1)
            *pSound2 = 0x12E0;
        else
            *pSound2 = 0x12E3;
        break;
    }
}
