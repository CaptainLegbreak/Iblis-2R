// 0x00000001404132B0  Source/D2Game/Player/PlrMsgCheats.cpp
// The "idall" cheat handler (D2R-only): passes the game's mode info (0x1403AE550: a mode, a flag from +0x5658 bit
// 11 and whether +0x108 is set) packed as (mode & 3) << 2 | flags to 0x140405EA0.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

struct D2GameModeInfoStrc
{
    unsigned char nMode;                               // +0x00
    unsigned char bFlag;                               // +0x01
    bool bSet;                                         // +0x02
};

D2GameModeInfoStrc sub_00000001403AE550(D2GameStrc* pGame);   // 0x00000001403AE550
void sub_0000000140405EA0(int nFlags);   // 0x0000000140405EA0

// 0x00000001404132B0
int PLRMSGCHEATS_CheatIdall(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const D2GameModeInfoStrc tInfo = sub_00000001403AE550(pGame);
    int nFlags = 0;
    if (tInfo.bFlag)
    {
        nFlags = 1;
    }
    if (tInfo.bSet)
    {
        nFlags |= 2;
    }

    sub_0000000140405EA0(((tInfo.nMode & 3) << 2) | nFlags);
    return 1;
}
