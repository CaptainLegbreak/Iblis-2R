struct Root_140ADC960
{
    char _pad000[0x5D8];
    void* pDefault;                 // 0x5D8
};

extern Root_140ADC960* g_0000000141DEB098;   // 0x0000000141DEB098

void sub_0000000140ADDD80(int* pError);   // 0x0000000140ADDD80

struct Holder_140ADC960
{
    char _pad00[0x08];
    void* pValue;                   // 0x08
};

// 0x0000000140ADC960
void* sub_0000000140ADC960(Holder_140ADC960* pHolder, int* pError)
{
    if (*pError > 0)
    {
        return nullptr;
    }
    *pError = 0;
    void* pValue = pHolder->pValue;
    if (pValue == nullptr)
    {
        sub_0000000140ADDD80(pError);
        pValue = g_0000000141DEB098->pDefault;
    }
    return pValue;
}
