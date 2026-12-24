// A comparison with captured state.
struct Compare_14016FE50
{

};
bool sub_000000014016F830(const Compare_14016FE50& tLess, const long long& a, const long long& b);   // 0x000000014016F830

// The middle one of three values by the given comparison.
// 0x000000014016FE50
const long long& sub_000000014016FE50(const long long& a, const long long& b, const long long& c)
{
    Compare_14016FE50 tLess;
    if (sub_000000014016F830(tLess, a, b))
    {
        if (sub_000000014016F830(tLess, b, c))
            return b;
        if (sub_000000014016F830(tLess, a, c))
            return c;
        return a;
    }
    if (sub_000000014016F830(tLess, a, c))
        return a;
    if (sub_000000014016F830(tLess, b, c))
        return c;
    return b;
}
