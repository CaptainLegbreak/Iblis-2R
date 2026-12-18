// D2R-only: caches a setting's value at +0x1E0, then refreshes. Written from the disassembly.

struct D2SettingStrc;

struct Unk_1414BE030
{
    char _unk0x000[0x1E0];
    int nSettingValue;                                 // +0x1E0
};

D2SettingStrc* sub_00000001400DD9F0();   // 0x00000001400DD9F0
int sub_0000000140D2E490(D2SettingStrc* pSetting);   // 0x0000000140D2E490
void sub_00000001414BCD70(Unk_1414BE030* pThis);   // 0x00000001414BCD70

// 0x00000001414BE030
void sub_00000001414BE030(Unk_1414BE030* pThis)
{
    pThis->nSettingValue = sub_0000000140D2E490(sub_00000001400DD9F0());
    sub_00000001414BCD70(pThis);
}
