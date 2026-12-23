struct Panel_140CB1810
{
    char pad0[0x168];
    bool bEnabled;          // 0x168
    char pad169[0x428 - 0x169];
    char tChild[0x8];       // 0x428
};

extern bool g_0000000141DEB848;   // 0x0000000141DEB848
struct Result_14008D2C0
{
    void Reset();   // 0x000000014008D2C0
};
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400A8E90();   // 0x00000001400A8E90
int sub_0000000140823E40(void* pSettings);   // 0x0000000140823E40
void sub_0000000140CB1810(Panel_140CB1810* pPanel);   // 0x0000000140CB1810

// 0x0000000140CB0900
void sub_0000000140CB0900(Panel_140CB1810* pPanel)
{
    ((Result_14008D2C0*)(pPanel->tChild))->Reset();
    pPanel->bEnabled = sub_0000000140823E40(((void*)sub_00000001400A8E90())) && !g_0000000141DEB848;
    sub_0000000140CB1810(pPanel);
}
