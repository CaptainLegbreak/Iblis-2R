// A comparison with captured state.
struct Compare_1405A0790
{
    void* pState;
};
bool sub_000000014059D340(const Compare_1405A0790& tLess, const long long& a, const long long& b);   // 0x000000014059D340

// The middle one of three values by the given comparison.
// 0x00000001405A0790
const long long& sub_00000001405A0790(const long long& a, const long long& b, const long long& c, Compare_1405A0790 tLess)
{
    if (sub_000000014059D340(tLess, a, b))
    {
        if (sub_000000014059D340(tLess, b, c))
            return b;
        if (sub_000000014059D340(tLess, a, c))
            return c;
        return a;
    }
    if (sub_000000014059D340(tLess, a, c))
        return a;
    if (sub_000000014059D340(tLess, b, c))
        return c;
    return b;
}
