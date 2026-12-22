struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2WarlockDamageContext;
struct D2WarlockDamagePayload;
struct D2RoomPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};
typedef int (*DamageFinderCallback)(D2WarlockDamageContext* pContext, D2UnitStrc* pTarget);
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_00000001403ACFE0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2RoomPositionStrc tPosition, int nRange, unsigned int dwFilter, DamageFinderCallback pfCallback, const D2WarlockDamagePayload* pArgs, int nFlags, int nUnused9, int nUnused10);   // 0x00000001403ACFE0

// 93847: 0x00000001404327D0 (no function here; every other marker is this build's)
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, const int& nX, const int& nY, int nRange, unsigned int nTargetFilter, DamageFinderCallback pCallback, const D2WarlockDamagePayload* pPayload, int nFlags, const char* szFile, int nLine)
{
    if (!pUnit)
        return;
    D2RoomPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = nX;
    tPosition.nY = nY;
    sub_00000001403ACFE0(pGame, pUnit, tPosition, nRange, nTargetFilter, pCallback, pPayload, nFlags, 0, 1);
}
