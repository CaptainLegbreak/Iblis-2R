struct D2UnknownResultStrc
{
    long long nCount;                       // 0x00
    double fValue;                          // 0x08
};

struct D2UnknownStrc
{
    D2UnknownResultStrc sub_00000001414FA980(double fLeft, double fRight, long long nCount) const;
};

// 0x00000001414FA980
D2UnknownResultStrc D2UnknownStrc::sub_00000001414FA980(double fLeft, double fRight, long long nCount) const
{
    D2UnknownResultStrc tResult;
    tResult.nCount = nCount + 1;
    tResult.fValue = fLeft + fRight;
    return tResult;
}
