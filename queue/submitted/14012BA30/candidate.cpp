// Applies the auto-map centring setting: on when the global flag is clear.
struct AutoMapCentersSetting_140098060;
AutoMapCentersSetting_140098060* sub_0000000140098060();   // 0x0000000140098060
void sub_00000001407B3040(void* pObjectArg, int nInput);   // 0x00000001407B3040
extern int g_0000000141DE1190;   // 0x0000000141DE1190

// 0x000000014012BA30
void sub_000000014012BA30()
{
    bool bValue = g_0000000141DE1190 == 0;
    AutoMapCentersSetting_140098060* pSetting = sub_0000000140098060();
    sub_00000001407B3040(pSetting, (unsigned char)bValue);
}
