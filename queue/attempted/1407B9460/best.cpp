struct Item_1407B9460;
struct Compare_1407B9460 {};

bool sub_00000001407B8C10(Compare_1407B9460, Item_1407B9460* pLeft, Item_1407B9460* pRight);   // 0x00000001407B8C10

// Return the median of the three pivot candidates using the sort comparator.
// 0x00000001407B9460
Item_1407B9460* sub_00000001407B9460(Item_1407B9460* a, Item_1407B9460* b, Item_1407B9460* c)
{
    if (sub_00000001407B8C10({}, a, b))
    {
        if (sub_00000001407B8C10({}, b, c))
            return b;
        if (sub_00000001407B8C10({}, a, c))
            return c;
        return a;
    }
    if (sub_00000001407B8C10({}, a, c))
        return a;
    if (sub_00000001407B8C10({}, b, c))
        return c;
    return b;
}
