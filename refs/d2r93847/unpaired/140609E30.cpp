// MainMenuHDPanel.cpp: when the setting 0x140212DA0 is on, the value of the setting 0x140212CD0; else 0x63.
// Written from the disassembly.

struct D2SettingStrc;

D2SettingStrc* sub_0000000140212DA0();   // 0x0000000140212DA0
D2SettingStrc* sub_0000000140212CD0();   // 0x0000000140212CD0
int sub_0000000140D2E490(D2SettingStrc* pSetting);   // 0x0000000140D2E490

// 0x0000000140609E30
int sub_0000000140609E30()
{
    if (sub_0000000140D2E490(sub_0000000140212DA0()))
        return sub_0000000140D2E490(sub_0000000140212CD0());
    return 0x63;
}
