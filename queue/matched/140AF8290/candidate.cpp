struct Key_0000000140AF7430;
bool sub_0000000140AF7430(const Key_0000000140AF7430* pLeft, const Key_0000000140AF7430* pRight);   // 0x0000000140AF7430

typedef const Key_0000000140AF7430* KeyPtr_140AF8290;

// Median of three for the sort: returns whichever of a, b and c holds the middle key.
// 0x0000000140AF8290
KeyPtr_140AF8290* sub_0000000140AF8290(KeyPtr_140AF8290* a, KeyPtr_140AF8290* b, KeyPtr_140AF8290* c)
{
    if (sub_0000000140AF7430(*a, *b))
    {
        if (sub_0000000140AF7430(*b, *c))
            return b;
        if (sub_0000000140AF7430(*a, *c))
            return c;
        return a;
    }
    if (sub_0000000140AF7430(*a, *c))
        return a;
    if (sub_0000000140AF7430(*b, *c))
        return c;
    return b;
}
