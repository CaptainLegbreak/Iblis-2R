// A comparison with captured state.
struct Compare_1407497B0
{
    bool sub_0000000140748F60(const long long& a, const long long& b);   // 0x0000000140748F60
};


// The middle one of three values by the given comparison.
// 0x00000001407497B0
const long long& sub_00000001407497B0(const long long& a, const long long& b, const long long& c)
{
    Compare_1407497B0 tLess;
    if (tLess.sub_0000000140748F60(a, b))
    {
        if (tLess.sub_0000000140748F60(b, c))
            return b;
        if (tLess.sub_0000000140748F60(a, c))
            return c;
        return a;
    }
    if (tLess.sub_0000000140748F60(a, c))
        return a;
    if (tLess.sub_0000000140748F60(b, c))
        return c;
    return b;
}
