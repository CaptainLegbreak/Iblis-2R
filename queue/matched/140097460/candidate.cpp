struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Settings_140097460
{
    char aUnknown0000[0x6684];
    int nValue;                            // 0x6684;
};

// Takes a new menu value over into the shared instance.
// 0x0000000140097460
void sub_0000000140097460(void* pThis, const int* pValue)
{
    const int nValue = *pValue;
    reinterpret_cast<Settings_140097460*>(sub_00000001407EA880())->nValue = nValue;
}
