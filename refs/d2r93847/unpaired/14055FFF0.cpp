// Based on Iblis-Codex SKILLS_SrvSt20_IronGolem (1.14d, SkillNec.cpp) and D2MOO (MIT).
// D2R finds the item through the caster's path target (type 4, by GUID) in the adjacent rooms, then checks the line
// to it, a distance of at most 50, a metal item, an item that is not in an inventory page, and a body location
// of 1-10 (0x14036ED10), instead of 1.14d's checks on the target unit.

struct D2GameStrc;
struct D2UnitStrc;
struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;

void sub_0000000140491B50(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140491B50
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
D2UnitStrc* PATH_GetTargetUnit(D2DynamicPathStrc* pDynamicPath);   // 0x0000000140341A40
void sub_0000000140341CB0(D2DynamicPathStrc* pDynamicPath, int* pTargetType, int* pTargetGUID);   // 0x0000000140341CB0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void DUNGEON_GetAdjacentRoomsListFromRoom(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc*** pppRoomList, int* pNumRooms);   // 0x00000001402EFDE0
D2UnitStrc* sub_00000001402EFD90_GetFirstUnit(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFD90
D2UnitStrc* sub_000000014034B4A0_GetRoomNext(D2UnitStrc* pUnit);   // 0x000000014034B4A0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
int sub_0000000140350550(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMask);   // 0x0000000140350550
int sub_0000000140325140(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140325140
bool sub_000000014033E890(D2UnitStrc* pUnit);   // 0x000000014033E890
unsigned char sub_000000014036CA10(D2UnitStrc* pItem);   // 0x000000014036CA10
unsigned char ITEMS_GetInvPage(D2UnitStrc* pItem);   // 0x000000014036CFE0
void sub_000000014036ED10(D2UnitStrc* pItem, unsigned char* pBodyLoc1, unsigned char* pBodyLoc2);   // 0x000000014036ED10

// 0x000000014055FFF0
int SKILLS_SrvSt20_IronGolem(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pItem = nullptr;
    sub_0000000140491B50(pGame, pUnit);
    if (!PATH_GetTargetUnit(sub_000000014034AE80(pUnit)))
    {
        return 0;
    }

    int nTargetType = 6;
    int nTargetGUID = -1;
    sub_0000000140341CB0(sub_000000014034AE80(pUnit), &nTargetType, &nTargetGUID);
    if (nTargetType != 4 || nTargetGUID == -1)
    {
        return 0;
    }

    D2ActiveRoomStrc** ppRoomList = nullptr;
    int nNumRooms = 0;
    DUNGEON_GetAdjacentRoomsListFromRoom(UNITS_GetRoom(pUnit), &ppRoomList, &nNumRooms);
    for (unsigned int i = 0; i < static_cast<unsigned int>(nNumRooms); ++i)
    {
        for (D2UnitStrc* pTarget = sub_00000001402EFD90_GetFirstUnit(ppRoomList[i]); pTarget; pTarget = sub_000000014034B4A0_GetRoomNext(pTarget))
        {
#line 254 "D2Game\\src\\Skills\\SkillNec.cpp"
            if (UNITS_GetUnitType(pTarget) == 4 && UNITS_GetUnitId(pTarget, __FILE__, __LINE__) == nTargetGUID)
            {
                pItem = pTarget;
            }
        }
    }

    if (!pItem || sub_0000000140350550(pUnit, pItem, 0x804) || static_cast<unsigned int>(sub_0000000140325140(pUnit, pItem)) > 50)
    {
        return 0;
    }

    if (!sub_000000014033E890(pItem))
    {
        return 0;
    }

    if (sub_000000014036CA10(pItem) && ITEMS_GetInvPage(pItem) != 0xFF)
    {
        return 0;
    }

    unsigned char nBodyLoc1;
    unsigned char nBodyLoc2;
    sub_000000014036ED10(pItem, &nBodyLoc1, &nBodyLoc2);
    if (nBodyLoc1 < 1 || nBodyLoc1 > 10)
    {
        return 0;
    }

    return 1;
}
