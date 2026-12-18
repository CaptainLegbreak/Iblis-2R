// 0x0000000140584B60  (D2R)
// A scroll/book skill: it only tells the player's client (packet 0x3F, 0x14047F520) which skill it used.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ClientStrc;

D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_000000014047F520(D2ClientStrc* pClient, unsigned short nSkillId);   // 0x000000014047F520

// 0x0000000140584B60
int sub_0000000140584B60(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    sub_000000014047F520(SUNIT_GetClientFromPlayer(pUnit), nSkillId);
    return 1;
}
