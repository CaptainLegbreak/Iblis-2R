struct Ratio_140FB8C80
{
    float fValue;

    Ratio_140FB8C80(float fRatio) : fValue(fRatio) {}
};

struct Counter_140FB8C80
{
    void* pVtbl;                            // 0x00
    unsigned int nTotal;                    // 0x08
};

void sub_0000000140FBB5C0(int* pCount);   // 0x0000000140FBB5C0

// 0x0000000140FB8C80
Ratio_140FB8C80 sub_0000000140FB8C80(const Counter_140FB8C80* pCounter)
{
    int nCount;
    sub_0000000140FBB5C0(&nCount);
    return Ratio_140FB8C80((float)nCount / (float)pCounter->nTotal);
}
