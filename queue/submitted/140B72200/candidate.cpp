struct Key_0000000140B713A0;
bool sub_0000000140B713A0(const Key_0000000140B713A0* pLeft, const Key_0000000140B713A0* pRight);   // 0x0000000140B713A0

typedef const Key_0000000140B713A0* KeyPtr_140B72200;

// Median of three for the sort: returns whichever of a, b and c holds the middle key.
// 0x0000000140B72200
KeyPtr_140B72200* sub_0000000140B72200(KeyPtr_140B72200* a, KeyPtr_140B72200* b, KeyPtr_140B72200* c)
{
    if (sub_0000000140B713A0(*a, *b))
    {
        if (sub_0000000140B713A0(*b, *c))
            return b;
        if (sub_0000000140B713A0(*a, *c))
            return c;
        return a;
    }
    if (sub_0000000140B713A0(*a, *c))
        return a;
    if (sub_0000000140B713A0(*b, *c))
        return c;
    return b;
}
