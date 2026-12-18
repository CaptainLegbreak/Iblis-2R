struct D2ClientStrc;
struct D2UnitStrc;

D2UnitStrc* CLIENTS_GetPlayerFromClient(D2ClientStrc* pClient, int bWarn);   // 0x0000000140484C90
void sub_0000000140347330(D2UnitStrc* pUnit, unsigned char nValue);   // 0x0000000140347330
void sub_0000000140477FC0(D2ClientStrc* pClient, unsigned char nValue);   // 0x0000000140477FC0

// 0x00000001404259A0
void sub_00000001404259A0(D2ClientStrc* pClient)
{
    sub_0000000140347330(CLIENTS_GetPlayerFromClient(pClient, 0), 3);
    sub_0000000140477FC0(pClient, 3);
}
