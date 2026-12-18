struct D2UnitStrc;
struct D2ClientStrc;

D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_0000000140477BD0(D2ClientStrc* pClient, void* pArg);   // 0x0000000140477BD0

// 0x0000000140425980
void sub_0000000140425980(D2UnitStrc* pPlayer, void* pArg)
{
    sub_0000000140477BD0(SUNIT_GetClientFromPlayer(pPlayer), pArg);
}
