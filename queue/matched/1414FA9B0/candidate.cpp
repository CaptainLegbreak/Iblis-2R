// 0x00000001414FA9B0  folds one value: counts it and keeps the minimum

struct sub_00000001414FA9B0_Result
{
    long long nCount;   // 0x00
    double dValue;      // 0x08
};

template <class T>
inline const T& Min(const T& a, const T& b)
{
    return b < a ? b : a;
}

struct sub_00000001414FA9B0_Fold
{
    sub_00000001414FA9B0_Result Step(double dCurrent, double dValue, long long nCount) const;
};

// 0x00000001414FA9B0
sub_00000001414FA9B0_Result sub_00000001414FA9B0_Fold::Step(double dCurrent, double dValue, long long nCount) const
{
    sub_00000001414FA9B0_Result tResult;
    tResult.nCount = nCount + 1;
    tResult.dValue = Min(dCurrent, dValue);
    return tResult;
}
