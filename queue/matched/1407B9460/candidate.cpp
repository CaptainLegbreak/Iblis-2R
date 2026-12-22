// A comparison with captured state.
struct Compare_1407B9460
{
    bool sub_00000001407B8C10(const long long& a, const long long& b);   // 0x00000001407B8C10
};


// The middle one of three values by the given comparison.
// 0x00000001407B9460
const long long& sub_00000001407B9460(const long long& a, const long long& b, const long long& c)
{
    Compare_1407B9460 tLess;
    if (tLess.sub_00000001407B8C10(a, b))
    {
        if (tLess.sub_00000001407B8C10(b, c))
            return b;
        if (tLess.sub_00000001407B8C10(a, c))
            return c;
        return a;
    }
    if (tLess.sub_00000001407B8C10(a, c))
        return a;
    if (tLess.sub_00000001407B8C10(b, c))
        return c;
    return b;
}
