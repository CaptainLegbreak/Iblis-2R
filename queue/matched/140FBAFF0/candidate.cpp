struct sub_0000000140FBAFF0_Value
{
    float fValue;

    sub_0000000140FBAFF0_Value(float f) : fValue(f) {}
};

struct sub_0000000140FBAFF0_Source
{
    char pad0x00[0x08];
    unsigned int nCount;                    // 0x08
};

// 0x0000000140FBBA70
void sub_0000000140FBBA70(float* pTotal);

// 0x0000000140FBAFF0
sub_0000000140FBAFF0_Value sub_0000000140FBAFF0(const sub_0000000140FBAFF0_Source* pSource)
{
    float fTotal;
    sub_0000000140FBBA70(&fTotal);
    return sub_0000000140FBAFF0_Value(fTotal / static_cast<float>(pSource->nCount));
}
