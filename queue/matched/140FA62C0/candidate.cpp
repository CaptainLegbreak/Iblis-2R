struct sub_0000000140FA62C0_Bounds
{
    int aValues[4];
};

// 0x0000000140FA62C0
sub_0000000140FA62C0_Bounds* sub_0000000140FA62C0(sub_0000000140FA62C0_Bounds* pBounds)
{
    for (int i = 0; i < 4; ++i)
        pBounds->aValues[i] = 0x7FFFFFFF;
    return pBounds;
}
