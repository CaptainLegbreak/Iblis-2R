// Stores whether the referenced mode is 0 and whether it is 2 in two global flags.
extern int g_0000000141999C30;   // 0x0000000141999C30
extern int g_00000001418E752C;   // 0x00000001418E752C

// 0x0000000140097640
void sub_0000000140097640(void* pUnused, const int* pnMode)
{
    int nMode = *pnMode;
    g_0000000141999C30 = nMode == 0;
    g_00000001418E752C = nMode == 2;
}
