struct D2GameStrc;
struct D2UnitStrc;
struct D2ClientStrc;

D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_00000001404799D0(D2ClientStrc* pClient, unsigned char nHeader, unsigned char nArg2, int nUnitGUID, bool bArg4);   // 0x00000001404799D0
// iblis: differs this caller passes 6 as the third argument, so it is a byte, not a bool

// 0x0000000140424F30
void sub_0000000140424F30(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_00000001404799D0(SUNIT_GetClientFromPlayer(pUnit), 0x62, 6, 0, false);
}
