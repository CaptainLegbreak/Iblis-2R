struct StatRecord;

struct Unit_140393590
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    char unk0x10[0x124 - 0x10];
    unsigned int dwFlags;                   // 0x124
    unsigned int dwFlagEx;                  // 0x128
};

StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStatId);   // 0x00000001400F94C0

inline bool IsAlive_140393590(Unit_140393590* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->dwAnimMode != 0 && pUnit->dwAnimMode != 17;
    case 1:
        return pUnit->dwAnimMode != 0 && pUnit->dwAnimMode != 12;
    default:
        if (pUnit->dwFlagEx & 0x4000000)
            return false;
        return true;
    }
}

// Always false; for a living player or monster with a target it only looks up stat 84 (0x54).
// 0x0000000140393590
bool sub_0000000140393590(unsigned char nVersion, Unit_140393590* pUnit, void* pUnused, void* pTarget)
{
    if (!pUnit || (unsigned int)pUnit->dwUnitType > 1 || (pUnit->dwFlags & 0x10000))
        return false;
    if (!IsAlive_140393590(pUnit))
        return false;
    if (pTarget)
        sub_00000001400F94C0(nVersion, 0x54);
    return false;
}
