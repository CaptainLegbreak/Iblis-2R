extern "C" float logf(float fValue);

extern float g_0000000141C1DA74;   // 0x0000000141C1DA74
extern float g_0000000141C1DA80;   // 0x0000000141C1DA80
extern float g_0000000141C1DA8C;   // 0x0000000141C1DA8C

// 0x0000000140040A10
void sub_0000000140040A10()
{
    const float fValue = 2.0f * logf(0.05f);
    g_0000000141C1DA74 = fValue;
    g_0000000141C1DA80 = fValue;
    g_0000000141C1DA8C = fValue;
}
