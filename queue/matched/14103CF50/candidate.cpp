struct Ratio_14103CF50
{
    float fValue;

    Ratio_14103CF50(float fRatio) : fValue(fRatio) {}
};

struct Counter_14103CF50
{
    void* pVtbl;                            // 0x00
    unsigned int nTotal;                    // 0x08
};

void sub_000000014103F890(int* pCount);   // 0x000000014103F890

// 0x000000014103CF50
Ratio_14103CF50 sub_000000014103CF50(const Counter_14103CF50* pCounter)
{
    int nCount;
    sub_000000014103F890(&nCount);
    return Ratio_14103CF50((float)nCount / (float)pCounter->nTotal);
}
