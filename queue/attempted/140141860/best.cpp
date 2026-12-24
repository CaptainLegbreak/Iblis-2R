struct Item_140141860;
struct Compare_140141860 {};

bool sub_0000000140140CC0(Compare_140141860, Item_140141860* pLeft, Item_140141860* pRight);   // 0x0000000140140CC0

// Return the median of the three pivot candidates using the sort comparator.
// 0x0000000140141860
Item_140141860* sub_0000000140141860(Item_140141860* a, Item_140141860* b, Item_140141860* c)
{
    if (sub_0000000140140CC0({}, a, b))
    {
        if (sub_0000000140140CC0({}, b, c))
            return b;
        if (sub_0000000140140CC0({}, a, c))
            return c;
        return a;
    }
    if (sub_0000000140140CC0({}, a, c))
        return a;
    if (sub_0000000140140CC0({}, b, c))
        return c;
    return b;
}
