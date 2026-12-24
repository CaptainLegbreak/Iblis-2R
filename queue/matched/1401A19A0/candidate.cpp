// Moves a state value from 7 to 8 and clears the float beside it.
extern int g_0000000141DEBBA8;     // 0x0000000141DEBBA8
extern float g_0000000141DEBBB0;   // 0x0000000141DEBBB0

// 0x00000001401A19A0
void sub_00000001401A19A0()
{
    if (g_0000000141DEBBA8 == 7)
    {
        g_0000000141DEBBA8 = 8;
        g_0000000141DEBBB0 = 0.0f;
    }
}
