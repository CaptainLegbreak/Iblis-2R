// D2R-only: the frame-limit setting's change handler: stores the new value in the "r_frame_limit" cvar and applies it.
// Written from the disassembly.

struct D2SettingStrc;

D2SettingStrc* sub_0000000140A17340(const char* szName);   // 0x0000000140A17340
void sub_0000000140A18AB0(D2SettingStrc* pSetting, int nValue);   // 0x0000000140A18AB0
void sub_00000001400EC370(int nFrameLimit);   // 0x00000001400EC370

// 0x00000001400DC8B0
void sub_00000001400DC8B0(void* pContext, const int* pValue)
{
    const int nValue = *pValue;
    D2SettingStrc* pSetting = sub_0000000140A17340("r_frame_limit");
    sub_0000000140A18AB0(pSetting, nValue);
    sub_00000001400EC370(nValue);
}
