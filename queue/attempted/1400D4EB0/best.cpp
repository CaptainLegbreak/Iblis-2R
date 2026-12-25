struct D2UnitStrc;
struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char pad00C[0x124 - 0x0C];
    unsigned int flags;                     // 0x124
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
struct OwnerRecord_1400F5790
{
    int n00;                                // 0x00
    int nKind;                              // 0x04
    int n08;                                // 0x08
    int nOwnerId;                           // 0x0C
};
OwnerRecord_1400F5790* sub_00000001400F5790(int nUnitId);   // 0x00000001400F5790
int sub_000000014006C7F0(Unit* pUnit);   // 0x000000014006C7F0
int sub_00000001400D2430(int nPlayerId, int nUnitId);   // 0x00000001400D2430
int sub_000000014006D0B0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nValue);   // 0x000000014006D0B0

inline int GetId_1400D4EB0(Unit* pUnit) { return !pUnit ? -1 : pUnit->id; }
inline int GetOwnerId_1400D4EB0(int nUnitId)
{
    OwnerRecord_1400F5790* pRecord = sub_00000001400F5790(nUnitId);
    return pRecord ? pRecord->nOwnerId : -1;
}
inline int GetOwnerKind_1400D4EB0(int nUnitId)
{
    OwnerRecord_1400F5790* pRecord = sub_00000001400F5790(nUnitId);
    return pRecord ? pRecord->nKind : 0;
}

inline bool Special(Unit* pPlayer, Unit* pUnit, int& nGroup)
{
    if (static_cast<unsigned int>(pUnit->dwUnitType) <= 1)
    {
        unsigned int nOwnerId = pUnit->id;
        if (pUnit->dwUnitType == 1)
            nOwnerId = GetOwnerId_1400D4EB0(nOwnerId);
        else if (sub_000000014006C7F0(pUnit))
            { nGroup = 9; return true; }
        if (nOwnerId == GetId_1400D4EB0(pPlayer))
        {
            if (GetOwnerKind_1400D4EB0(pUnit->id) != 7)
                { nGroup = 7; return true; }
            { nGroup = 8; return true; }
        }
        if (nOwnerId != ~0u)
        {
            if (sub_00000001400D2430(GetId_1400D4EB0(pPlayer), nOwnerId))
                { nGroup = 8; return true; }
            if ((pUnit->flags & 4) && sub_000000014006D0B0(reinterpret_cast<D2UnitStrc*>(sub_000000014006B290(g_PlayerIndex)), reinterpret_cast<D2UnitStrc*>(pUnit), -1))
                { nGroup = 10; return true; }
        }
    }
    return false;
}
inline int ByType(Unit* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 4: return 3;
    case 5: return 4;
    default: return -1;
    }
}
// Which group of units one belongs to for the player: friend, foe, pet, corpse, or just its type.
// 0x00000001400D4EB0
int sub_00000001400D4EB0(void* pUnused, Unit* pPlayer, Unit* pUnit)
{
    if (pUnit->dwUnitType == 1)
    {
        if (sub_000000014006C7F0(pUnit))
            return 6;
        if (!(pUnit->flags & 4) && (pUnit->flags & 2))
            return 5;
    }
    if (static_cast<unsigned int>(pUnit->dwUnitType) <= 1)
    {
        unsigned int nOwnerId = pUnit->id;
        if (pUnit->dwUnitType == 1)
            nOwnerId = GetOwnerId_1400D4EB0(nOwnerId);
        else if (sub_000000014006C7F0(pUnit))
            return 9;
        if (nOwnerId == GetId_1400D4EB0(pPlayer))
        {
            if (GetOwnerKind_1400D4EB0(pUnit->id) != 7)
                return 7;
            return 8;
        }
        if (nOwnerId != ~0u)
        {
            if (sub_00000001400D2430(GetId_1400D4EB0(pPlayer), nOwnerId))
                return 8;
            if ((pUnit->flags & 4) && sub_000000014006D0B0(reinterpret_cast<D2UnitStrc*>(sub_000000014006B290(g_PlayerIndex)), reinterpret_cast<D2UnitStrc*>(pUnit), -1))
                return 10;
        }
    }
    return ByType(pUnit);
}
