// 0x000000014146C380  folds one value: counts it and keeps the minimum

struct sub_000000014146C380_Result
{
    long long nCount;   // 0x00
    double dValue;      // 0x08
};

template <class T>
inline const T& Min(const T& a, const T& b)
{
    return b < a ? b : a;
}

struct sub_000000014146C380_Fold
{
    sub_000000014146C380_Result Step(double dCurrent, double dValue, long long nCount) const;
};

// 0x000000014146C380
sub_000000014146C380_Result sub_000000014146C380_Fold::Step(double dCurrent, double dValue, long long nCount) const
{
    sub_000000014146C380_Result tResult;
    tResult.nCount = nCount + 1;
    tResult.dValue = Min(dCurrent, dValue);
    return tResult;
}
