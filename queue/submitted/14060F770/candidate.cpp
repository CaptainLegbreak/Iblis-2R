// A comparison with captured state.
struct Compare_14060F770
{
    void* pState;
};
bool sub_000000014060C280(const Compare_14060F770& tLess, const long long& a, const long long& b);   // 0x000000014060C280

// The middle one of three values by the given comparison.
// 0x000000014060F770
const long long& sub_000000014060F770(const long long& a, const long long& b, const long long& c, Compare_14060F770 tLess)
{
    if (sub_000000014060C280(tLess, a, b))
    {
        if (sub_000000014060C280(tLess, b, c))
            return b;
        if (sub_000000014060C280(tLess, a, c))
            return c;
        return a;
    }
    if (sub_000000014060C280(tLess, a, c))
        return a;
    if (sub_000000014060C280(tLess, b, c))
        return c;
    return b;
}
