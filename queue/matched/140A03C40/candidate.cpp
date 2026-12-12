extern const short g_00000001416609E0[];   // 0x00000001416609E0
extern const char g_00000001416611A0[];   // 0x00000001416611A0

// 0x0000000140A03C40
const char* sub_0000000140A03C40(unsigned int n)
{
    if (n >= 0x187)
        return 0;
    return g_00000001416611A0 + g_00000001416609E0[n];
}
