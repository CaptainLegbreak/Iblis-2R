extern const short g_0000000141660D10[];   // 0x0000000141660D10
extern const char g_00000001416611A0[];   // 0x00000001416611A0

// 0x0000000140A03C10
const char* sub_0000000140A03C10(unsigned int nIndex)
{
    return g_00000001416611A0 + g_0000000141660D10[nIndex < 0x102 ? nIndex : 0];
}
