// 0x0000000140580F20  the respec: refunds the skills and the stat points, refreshes the items and the stats
// mxl2012-d2r: "D2R respec 0x580f20: skill refund 0x4360f0, stat reset 0x52ddf0, ..." (spent on quest 41's
// reward or a respec token).
// iblis: std:c++17

struct D2GameStrc;
struct D2UnitStrc;

void sub_00000001404360F0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001404360F0
void sub_000000014052DDF0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014052DDF0
void D2GAME_ITEMS_UpdateInventoryItems(D2GameStrc* pGame, D2UnitStrc* pPlayer, int a3, int a4);   // 0x0000000140470C90
void sub_00000001402F3760(D2UnitStrc* pUnit);   // 0x00000001402F3760
void sub_0000000140474D60(D2UnitStrc* pUnit);   // 0x0000000140474D60
void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget);   // 0x0000000140491960

// 0x0000000140580F20
bool sub_0000000140580F20(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    sub_00000001404360F0(pGame, pPlayer);
    sub_000000014052DDF0(pGame, pPlayer);
    D2GAME_ITEMS_UpdateInventoryItems(pGame, pPlayer, 0, 0);
    sub_00000001402F3760(pPlayer);
    sub_0000000140474D60(pPlayer);
    SUNIT_AttachSound(pPlayer, 2, pPlayer);
    return true;
}
