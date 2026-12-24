struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
};
struct UnitGuid_14036AF00
{
    int nType;                              // 0x00
    int nId;                                // 0x04
};
typedef int (*EVENTFUNCTION)(D2GameStrc* pGame, int nEvent, D2UnitStrc* pUnit, D2UnitStrc* pOwner, void* pDamage, int nSkillId, int nSkillLevel, int nOwnerGuid, UnitGuid_14036AF00* pGuid);
extern const EVENTFUNCTION g_0000000141572750[41];   // 0x0000000141572750
struct Event_14037DF00;
Event_14037DF00* sub_000000014037DF00(void* pGame, D2UnitStrc* pUnit, int nEvent, int nSkillId, int nSkillLevel, int nOwnerGuid, void* pFunction, int nType, int nState, D2UnitStrc* pOwner);   // 0x000000014037DF00
// iblis: differs the same object under the type this unit uses

inline int GetUnitType(D2UnitStrc* pUnit) { if (!pUnit) return 6; return pUnit->dwUnitType; }
inline int GetUnitId(D2UnitStrc* pUnit) { if (!pUnit) return -1; return pUnit->dwUnitId; }
inline UnitGuid_14036AF00 GetUnitGuid(D2UnitStrc* pUnit)
{
    UnitGuid_14036AF00 tGuid;
    tGuid.nType = GetUnitType(pUnit);
    tGuid.nId = GetUnitId(pUnit);
    return tGuid;
}

// Runs an event function at once for event 14 and registers it on the unit for every other event.
// 0x000000014036AF00
long long sub_000000014036AF00(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, int nSkillId, int nSkillLevel, int nOwnerGuid, int nFunction, int nType, int nState, D2UnitStrc* pOwner)
{
    if (nFunction < 0 || nFunction > 40)
        return 0;
    const EVENTFUNCTION pfnEvent = g_0000000141572750[nFunction];
    if (!pfnEvent)
        return 0;
    if (nEvent == 14)
    {
        const UnitGuid_14036AF00 tGuid = GetUnitGuid(pOwner);
        return pfnEvent(pGame, 14, pUnit, pOwner, nullptr, nSkillId, nSkillLevel, nOwnerGuid, const_cast<UnitGuid_14036AF00*>(&tGuid));
    }
    return reinterpret_cast<long long>(sub_000000014037DF00(pGame, pUnit, nEvent, nSkillId, nSkillLevel, nOwnerGuid, pfnEvent, nType, nState, pOwner));
}
