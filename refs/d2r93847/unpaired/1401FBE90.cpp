// bc/sort.h: median of three for a sort of string views, with the checked comparison (0x1401FB880, the empty
// less-than predicate by value): returns a reference to the median of a, b and c.

struct sub_00000001401FB880_StringView
{
    const char* pData;                                 // +0x00
    unsigned long long nLength;                        // +0x08
};

struct sub_00000001401FB880_Less
{
};

bool sub_00000001401FB880(sub_00000001401FB880_Less comp, const sub_00000001401FB880_StringView& x, const sub_00000001401FB880_StringView& y);   // 0x00000001401FB880

// 0x00000001401FBE90
const sub_00000001401FB880_StringView& sub_00000001401FBE90(const sub_00000001401FB880_StringView& a, const sub_00000001401FB880_StringView& b,
                                                             const sub_00000001401FB880_StringView& c, sub_00000001401FB880_Less comp)
{
    if (sub_00000001401FB880(comp, a, b))
    {
        if (sub_00000001401FB880(comp, b, c))
            return b;
        if (sub_00000001401FB880(comp, a, c))
            return c;
        return a;
    }
    if (sub_00000001401FB880(comp, a, c))
        return a;
    if (sub_00000001401FB880(comp, b, c))
        return c;
    return b;
}
