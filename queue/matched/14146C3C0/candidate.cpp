// 0x000000014146C3C0  folds one value: counts it and keeps the maximum

struct sub_000000014146C3C0_Result
{
    long long nCount;   // 0x00
    double dValue;      // 0x08
};

template <class T>
inline const T& Max(const T& a, const T& b)
{
    return !(a < b) ? a : b;
}

struct sub_000000014146C3C0_Fold
{
    sub_000000014146C3C0_Result Step(double dCurrent, double dValue, long long nCount) const;
};

// 0x000000014146C3C0
sub_000000014146C3C0_Result sub_000000014146C3C0_Fold::Step(double dCurrent, double dValue, long long nCount) const
{
    sub_000000014146C3C0_Result tResult;
    tResult.nCount = nCount + 1;
    tResult.dValue = Max(dCurrent, dValue);
    return tResult;
}
