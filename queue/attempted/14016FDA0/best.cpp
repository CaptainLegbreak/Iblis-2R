struct Item_14016FDA0;
struct Compare_14016FDA0 {};

bool sub_000000014016F3F0(Compare_14016FDA0, Item_14016FDA0* pLeft, Item_14016FDA0* pRight);   // 0x000000014016F3F0

// Return the median of the three pivot candidates using the sort comparator.
// 0x000000014016FDA0
Item_14016FDA0* sub_000000014016FDA0(Item_14016FDA0* a, Item_14016FDA0* b, Item_14016FDA0* c)
{
    if (sub_000000014016F3F0({}, a, b))
    {
        if (sub_000000014016F3F0({}, b, c))
            return b;
        if (sub_000000014016F3F0({}, a, c))
            return c;
        return a;
    }
    if (sub_000000014016F3F0({}, a, c))
        return a;
    if (sub_000000014016F3F0({}, b, c))
        return c;
    return b;
}
