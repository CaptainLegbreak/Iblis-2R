struct D2ActiveRoomStrc;
struct D2UnitStrc;
struct D2GameStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

struct Context_1403624A0;
int sub_00000001403624A0(Context_1403624A0* pContext);   // 0x00000001403624A0

// Where a search starts: the room and a second word left zero here.
struct Area_1403624B0
{
    D2ActiveRoomStrc* pRoom;
    void* pExtra;
    Area_1403624B0(D2ActiveRoomStrc* pRoomArg) : pRoom(pRoomArg), pExtra(nullptr) {}
};

int sub_00000001403612D0(D2GameStrc* pGame, D2UnitStrc* pUnit, Area_1403624B0 tArea, int nRange, int nFlags, int (*pfnVisit)(Context_1403624A0*), int* pCount, int nZero, int nUnused8, int nUnused9);   // 0x00000001403612D0

// Counts the units the area search around pUnit finds (the search flags are or-ed with 0xA783).
// 0x00000001403624B0
int sub_00000001403624B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nCount, int nRange, int nFlags)
{
    nCount = 0;
    if (pGame && pUnit)
    {
        Area_1403624B0 tArea(UNITS_GetRoom(pUnit));
        Area_1403624B0 tCopy = tArea;
        sub_00000001403612D0(pGame, pUnit, tCopy, nRange, nFlags | 0xA783, sub_00000001403624A0, &nCount, 0, 0, 0);
    }
    return nCount;
}
