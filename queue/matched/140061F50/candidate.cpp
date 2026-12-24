extern int g_PlayerIndex;   // 0x0000000141DD2314
struct Unit;
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void sub_000000014006EAB0();   // 0x000000014006EAB0
void sub_000000014006EBD0();   // 0x000000014006EBD0

// 0x0000000140061F50
bool sub_0000000140061F50()
{
    if (((void*)sub_000000014006B290(g_PlayerIndex)))
        sub_000000014006EAB0();
    sub_000000014006EBD0();
    return true;
}
