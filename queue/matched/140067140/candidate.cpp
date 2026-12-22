extern int g_PlayerIndex;   // 0x0000000141EBE5EC
struct Unit;
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void sub_00000001400789F0();   // 0x00000001400789F0
void sub_0000000140078B10();   // 0x0000000140078B10

// 0x0000000140067140
bool sub_0000000140067140()
{
    if (((void*)sub_0000000140073B10(g_PlayerIndex)))
        sub_00000001400789F0();
    sub_0000000140078B10();
    return true;
}
