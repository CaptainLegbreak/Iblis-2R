// A comparison with captured state.
struct Compare_140141910
{

};
bool sub_0000000140141120(const Compare_140141910& tLess, const long long& a, const long long& b);   // 0x0000000140141120

// The middle one of three values by the given comparison.
// 0x0000000140141910
const long long& sub_0000000140141910(const long long& a, const long long& b, const long long& c)
{
    Compare_140141910 tLess;
    if (sub_0000000140141120(tLess, a, b))
    {
        if (sub_0000000140141120(tLess, b, c))
            return b;
        if (sub_0000000140141120(tLess, a, c))
            return c;
        return a;
    }
    if (sub_0000000140141120(tLess, a, c))
        return a;
    if (sub_0000000140141120(tLess, b, c))
        return c;
    return b;
}
