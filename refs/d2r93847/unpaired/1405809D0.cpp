// Sends the player's client packet 0x14 (SkillItem.cpp).

struct D2GameStrc;
struct D2UnitStrc;
struct D2ClientStrc;

D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_0000000140480650(D2ClientStrc* pClient, unsigned char nHeader);   // 0x0000000140480650

// 0x00000001405809D0
bool sub_00000001405809D0(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    sub_0000000140480650(SUNIT_GetClientFromPlayer(pPlayer), 0x14);
    return true;
}
