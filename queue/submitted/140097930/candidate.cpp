struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Settings_140097930
{
    char aUnknown0000[0x6668];
    float fValue; //;
};

// Takes a new menu value over into the shared instance.
// 0x0000000140097930
void sub_0000000140097930(void* pThis, const int* pValue)
{
    const float fValue = *pValue / 1000.0f;
    reinterpret_cast<Settings_140097930*>(sub_00000001407EA880())->fValue = fValue;
}
