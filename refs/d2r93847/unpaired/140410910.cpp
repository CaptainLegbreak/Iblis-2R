// 0x0000000140410910  Source/D2Game/Player/PlrMsgCheats.cpp
// The "level" cheat handler (D2R-only): sends the player's client packet 0x61 with its argument, read as a number.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;
struct D2ClientStrc;

D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
void D2GAME_PACKETS_SendPacket0x61(D2ClientStrc* pClient, unsigned char nValue);   // 0x0000000140480F30

// 0x0000000140410910
int PLRMSGCHEATS_CheatLevel(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pPlayer);
    D2GAME_PACKETS_SendPacket0x61(pClient, sub_00000001412DA3A4(szArgs));
    return 1;
}
