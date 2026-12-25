struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Settings_140097350
{
    char aUnknown0000[0x668C];
    unsigned int nFirst;                    // 0x668C
    char aUnknownNext[0xE674];
    unsigned int nSecond;                   // 0x14D04
};

// Takes a new value over into the shared instance, in both places that hold it.
// 0x0000000140097350
void sub_0000000140097350(void* pThis, const unsigned int* pValue)
{
    const unsigned int nValue = *pValue;
    Settings_140097350* pSettings = reinterpret_cast<Settings_140097350*>(sub_00000001407EA880());
    pSettings->nFirst = nValue;
    pSettings->nSecond = nValue;
}
