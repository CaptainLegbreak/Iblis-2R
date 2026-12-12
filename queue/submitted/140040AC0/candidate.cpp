extern "C" float logf(float fValue);

extern float g_0000000141D0CC44;   // 0x0000000141D0CC44
extern float g_0000000141D0CC50;   // 0x0000000141D0CC50
extern float g_0000000141D0CC5C;   // 0x0000000141D0CC5C

// 0x0000000140040AC0
void sub_0000000140040AC0()
{
    const float fValue = 2.0f * logf(0.05f);
    g_0000000141D0CC44 = fValue;
    g_0000000141D0CC50 = fValue;
    g_0000000141D0CC5C = fValue;
}
