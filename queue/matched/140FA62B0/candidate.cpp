struct sub_0000000140FA62B0_Bounds
{
    int aValues[4];
};

// 0x0000000140FA62B0
sub_0000000140FA62B0_Bounds* sub_0000000140FA62B0(sub_0000000140FA62B0_Bounds* pBounds)
{
    for (int i = 0; i < 4; ++i)
        pBounds->aValues[i] = (int)0x80000000;
    return pBounds;
}
