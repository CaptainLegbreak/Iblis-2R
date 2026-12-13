struct sub_0000000140823E40_Pipe;
void* sub_00000001400A9B80();   // 0x00000001400A9B80
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs the caller tests the int it returns
bool sub_00000001400A3BB0(void* pTable, unsigned long long nHash);   // 0x00000001400A3BB0

struct State_14014E2A0
{
    char aUnk00[0x5C];
    unsigned char nMode;   // 0x5C
};
extern State_14014E2A0* g_0000000141E11688;   // 0x0000000141E11688
extern void* g_0000000141EF6918;   // 0x0000000141EF6918

// 0x000000014014E2A0
int sub_000000014014E2A0()
{
    bool bReady = sub_0000000140823E40(static_cast<sub_0000000140823E40_Pipe*>(sub_00000001400A9B80())) != 0;
    State_14014E2A0* pState = g_0000000141E11688;
    if (pState && pState->nMode == 1)
        return 0;
    if (!sub_00000001400A3BB0(g_0000000141EF6918, 0xF2D7CF8E9CC08212ull) || !bReady)
        return 0;
    return 0x10;
}
