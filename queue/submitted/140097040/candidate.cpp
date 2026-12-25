struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Settings_140097040
{
    char aUnknown0000[0x66EA];
    bool bValue; //;
};

// Takes a new menu value over into the shared instance.
// 0x0000000140097040
void sub_0000000140097040(void* pThis, const int* pValue)
{
    const bool bValue = *pValue != 0;
    reinterpret_cast<Settings_140097040*>(sub_00000001407EA880())->bValue = bValue;
}
