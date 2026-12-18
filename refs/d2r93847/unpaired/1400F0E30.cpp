// bc/sort.h: median of three with the checked comparison (0x1400F08F0, comp by value): returns a reference to
// the median of a, b and c.

struct sub_00000001400F08F0_Predicate
{
    void* pCapture;
};

bool sub_00000001400F08F0(sub_00000001400F08F0_Predicate comp, void* const& x, void* const& y);   // 0x00000001400F08F0

// 0x00000001400F0E30
void* const& sub_00000001400F0E30(void* const& a, void* const& b, void* const& c, sub_00000001400F08F0_Predicate comp)
{
    if (sub_00000001400F08F0(comp, a, b))
    {
        if (sub_00000001400F08F0(comp, b, c))
            return b;
        if (sub_00000001400F08F0(comp, a, c))
            return c;
        return a;
    }
    if (sub_00000001400F08F0(comp, a, c))
        return a;
    if (sub_00000001400F08F0(comp, b, c))
        return c;
    return b;
}
