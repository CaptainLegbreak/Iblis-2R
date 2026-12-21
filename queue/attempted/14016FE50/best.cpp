struct Item_14016FE50;
struct Compare_14016FE50 {};

bool sub_000000014016F830(Compare_14016FE50, Item_14016FE50* pLeft, Item_14016FE50* pRight);   // 0x000000014016F830

// Return the median of the three pivot candidates using the sort comparator.
// 0x000000014016FE50
Item_14016FE50* sub_000000014016FE50(Item_14016FE50* a, Item_14016FE50* b, Item_14016FE50* c)
{
    if (sub_000000014016F830({}, a, b))
    {
        if (sub_000000014016F830({}, b, c))
            return b;
        if (sub_000000014016F830({}, a, c))
            return c;
        return a;
    }
    if (sub_000000014016F830({}, a, c))
        return a;
    if (sub_000000014016F830({}, b, c))
        return c;
    return b;
}
