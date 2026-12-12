// Moves a state value from 7 to 8 and clears the float beside it.
extern int g_00000001419E95C0;     // 0x00000001419E95C0
extern float g_00000001419E95C8;   // 0x00000001419E95C8

// 0x00000001401E4230
void sub_00000001401E4230()
{
    if (g_00000001419E95C0 == 7)
    {
        g_00000001419E95C0 = 8;
        g_00000001419E95C8 = 0.0f;
    }
}
