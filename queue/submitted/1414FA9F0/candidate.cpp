// 0x00000001414FA9F0  folds one value: counts it and keeps the maximum

struct sub_00000001414FA9F0_Result
{
    long long nCount;   // 0x00
    double dValue;      // 0x08
};

template <class T>
inline const T& Max(const T& a, const T& b)
{
    return !(a < b) ? a : b;
}

struct sub_00000001414FA9F0_Fold
{
    sub_00000001414FA9F0_Result Step(double dCurrent, double dValue, long long nCount) const;
};

// 0x00000001414FA9F0
sub_00000001414FA9F0_Result sub_00000001414FA9F0_Fold::Step(double dCurrent, double dValue, long long nCount) const
{
    sub_00000001414FA9F0_Result tResult;
    tResult.nCount = nCount + 1;
    tResult.dValue = Max(dCurrent, dValue);
    return tResult;
}
