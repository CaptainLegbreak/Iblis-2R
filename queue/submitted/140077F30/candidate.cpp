struct Settings_077F30
{
    char pad0[0x18];
    float f18;
};

extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
bool sub_00000001400CB210();   // 0x00000001400CB210
void sub_000000014026C470(void* pThis, bool bFlag, float fValue);   // 0x000000014026C470

// 0x0000000140077F30
void sub_0000000140077F30(void* pThis)
{
    float fValue = g_0000000141E11688->f18;
    bool bFlag = sub_00000001400CB210();
    sub_000000014026C470(pThis, bFlag, fValue);
}
