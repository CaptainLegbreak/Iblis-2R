// Shows the frame count from 0x140F0EDF0, rounded up, as ImGui text.

float sub_0000000140F0EDF0();   // 0x0000000140F0EDF0
float RoundUpFrame(float fFrames);   // 0x00000001412DF34C
void sub_0000000140CDD4B0_Text(const char* szFormat, ...);   // 0x0000000140CDD4B0

// 0x0000000140EFCDE0
void sub_0000000140EFCDE0()
{
    sub_0000000140CDD4B0_Text("%d", (int)RoundUpFrame(sub_0000000140F0EDF0()));
}
