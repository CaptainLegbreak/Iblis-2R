struct Unit_1400E0770
{
    int dwUnitType;                         // 0x00
};

#pragma pack(push, 1)
struct SkillPacket_1400E1770
{
    char unk0x00[0x6];
    unsigned short nSkillId;                // 0x06
    unsigned char nSkillLevel;              // 0x08
    unsigned char nUnitType;                // 0x09
    int nUnitId;                            // 0x0A
    unsigned short nX;                      // 0x0E
    unsigned short nY;                      // 0x10
};
#pragma pack(pop)

// An argument of an event: a number or a pointer.
union EventArg_1400E1770
{
    int nValue;
    void* pValue;
};
struct Event_1400E1770
{
    EventArg_1400E1770 aArgs[7];            // 0x00
};

struct sub_000000014006DF60_Object;
void sub_00000001400B2F80(sub_000000014006DF60_Object* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400B2F80
void sub_00000001400CF410(int nEvent, Unit_1400E0770* pUnit, void* pArg);   // 0x00000001400CF410
// iblis: differs the parameters the caller really passes, and types of this unit
void MONSTER_HandleMonsterCommand(int nEvent, Unit_1400E0770* pUnit, void* pArg, int nValue);   // 0x00000001400BA4F0
// iblis: differs the parameters the caller really passes, and types of this unit
void sub_00000001400D8320(int nEvent, Unit_1400E0770* pUnit, void* pArg, int nValue);   // 0x00000001400D8320
// iblis: differs the parameters the caller really passes, and types of this unit

static __forceinline int UnitGetType(const Unit_1400E0770* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

static __forceinline void UNITS_SendEvent(int nEvent, Unit_1400E0770* pUnit, void* pArg, int nValue)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
        sub_00000001400D8320(nEvent, pUnit, pArg, nValue);
        break;
    case 1:
        MONSTER_HandleMonsterCommand(nEvent, pUnit, pArg, 0);
        break;
    case 2:
        sub_00000001400CF410(nEvent, pUnit, pArg);
        break;
    }
}

// The server says that a unit uses a skill on another one: moves it to its place and starts the skill.
// 0x00000001400E1770
void sub_00000001400E1770(Unit_1400E0770* pUnit, const SkillPacket_1400E1770* pPacket)
{
    const unsigned short nSkillId = pPacket->nSkillId;
    const int nUnitId = pPacket->nUnitId;
    if (!pUnit)
        return;
    const int nType = UnitGetType(pUnit);
    if (nType == 0 || nType == 1)
        sub_00000001400B2F80((sub_000000014006DF60_Object*)pUnit, pPacket->nX, pPacket->nY, 0, 0, 0);
    Event_1400E1770 tEvent = {};
    tEvent.aArgs[0].nValue = nSkillId;
    tEvent.aArgs[1].nValue = -1;
    tEvent.aArgs[2].nValue = pPacket->nUnitType;
    tEvent.aArgs[3].nValue = nUnitId;
    tEvent.aArgs[4].nValue = pPacket->nSkillLevel;
    UNITS_SendEvent(22, pUnit, &tEvent, 1);
}
