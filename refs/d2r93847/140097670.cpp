// D2Prism.cpp: stores the mode in 0x14336F564, applies it to the setting 0x1432F09B0 as a bool, then runs
// 0x1407A56A0 on 0x14336EAE0. Written from the disassembly.

struct D2SettingStrc;

extern int g_000000014336F564;   // 0x000000014336F564
extern D2SettingStrc* g_00000001432F09B0;   // 0x00000001432F09B0
extern unsigned char g_000000014336EAE0[];   // 0x000000014336EAE0
void sub_0000000140A18AB0(D2SettingStrc* pSetting, int nValue);   // 0x0000000140A18AB0
void sub_00000001407A56A0(void* pObject);   // 0x00000001407A56A0

// 0x000000014065B1A0
void sub_000000014065B1A0(int nMode)
{
    g_000000014336F564 = nMode;
    if (nMode)
        sub_0000000140A18AB0(g_00000001432F09B0, 1);
    else
        sub_0000000140A18AB0(g_00000001432F09B0, 0);
    sub_00000001407A56A0(g_000000014336EAE0);
}
