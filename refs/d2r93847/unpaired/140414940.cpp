// 0x0000000140414940  Source/D2Game/Player/PlrMsgCheats.cpp
// The "chronicleFill" cheat handler (D2R-only): runs 0x140417D80 over the player's room and its neighbours for the
// units 0x140416520 accepts (not players, missiles or objects), with the player as the data. Handler signature as
// the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

typedef int (*UNITFILTER)(D2UnitStrc* pUnit);

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void sub_0000000140417D80(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nArg, UNITFILTER pfFilter, void* pData);   // 0x0000000140417D80
int sub_0000000140416520(D2UnitStrc* pUnit);   // 0x0000000140416520

// 0x0000000140414940
int PLRMSGCHEATS_CheatChronicleFill(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    sub_0000000140417D80(pGame, pRoom, 1, sub_0000000140416520, pPlayer);
    return 1;
}
