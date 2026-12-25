struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Settings_140097380
{
    char aUnknown0000[0x665C];
    unsigned int nFirst;                    // 0x665C
    unsigned int nSecond;                   // 0x6660
};

// Takes a new value over into the shared instance, in both places that hold it.
// 0x0000000140097380
void sub_0000000140097380(void* pThis, const unsigned int* pValue)
{
    const unsigned int nValue = *pValue;
    Settings_140097380* pSettings = reinterpret_cast<Settings_140097380*>(sub_00000001407EA880());
    pSettings->nFirst = nValue;
    pSettings->nSecond = nValue;
}
