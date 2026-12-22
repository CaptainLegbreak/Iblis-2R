// iblis: fp:fast
struct D2FloatArrayStrc
{
    float* pValues;                         // 0x00
    unsigned int nCount;                    // 0x08
};

// Number of leading zero values.
// 0x0000000140FBFCB0
unsigned int sub_0000000140FBFCB0(const D2FloatArrayStrc* pArray)
{
    unsigned int nIndex = 0;
    while (nIndex < pArray->nCount && 0.0f == pArray->pValues[nIndex])
        ++nIndex;
    return nIndex;
}
