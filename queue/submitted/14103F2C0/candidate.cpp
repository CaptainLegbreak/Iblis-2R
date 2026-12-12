struct sub_000000014103F2C0_Value
{
    float fValue;

    sub_000000014103F2C0_Value(float f) : fValue(f) {}
};

struct sub_000000014103F2C0_Source
{
    char pad0x00[0x08];
    unsigned int nCount;                    // 0x08
};

// 0x000000014103FD40
void sub_000000014103FD40(float* pTotal);

// 0x000000014103F2C0
sub_000000014103F2C0_Value sub_000000014103F2C0(const sub_000000014103F2C0_Source* pSource)
{
    float fTotal;
    sub_000000014103FD40(&fTotal);
    return sub_000000014103F2C0_Value(fTotal / static_cast<float>(pSource->nCount));
}
