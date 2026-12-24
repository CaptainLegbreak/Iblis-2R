struct StatRecord;

struct Unit_140393E10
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

inline bool IsAlive_140393E10(Unit_140393E10* pUnit)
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

struct StatList;
struct D2UnitStrc;
void SKILLS_RemoveStateAndRefreshPassives(unsigned char nVersion, D2UnitStrc* pUnit, int nState, StatList* pStatList);   // 0x00000001403AEE60

// Removes a state; for a living player or monster with a list it also looks up stat 84 (0x54).
// 0x0000000140393E10
void sub_0000000140393E10(unsigned char nVersion, Unit_140393E10* pUnit, int nState, StatList* pStatList)
{
    if (pUnit && (unsigned int)pUnit->dwUnitType <= 1 && !(pUnit->dwFlags & 0x10000) && IsAlive_140393E10(pUnit) && pStatList)
        sub_00000001400F94C0(nVersion, 0x54);
    SKILLS_RemoveStateAndRefreshPassives(nVersion, reinterpret_cast<D2UnitStrc*>(pUnit), nState, pStatList);
}
