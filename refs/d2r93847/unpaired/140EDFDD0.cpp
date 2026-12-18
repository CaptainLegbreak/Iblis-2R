// Stores 0x140EDFD60 of the squared value in the float global 0x1428042D0.

float sub_0000000140EDFD60(float fValue);   // 0x0000000140EDFD60
extern float g_00000001428042D0;   // 0x00000001428042D0

// 0x0000000140EDFDD0
void sub_0000000140EDFDD0(float fValue)
{
    g_00000001428042D0 = sub_0000000140EDFD60(fValue * fValue);
}
