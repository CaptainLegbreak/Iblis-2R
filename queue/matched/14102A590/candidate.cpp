struct sub_000000014102A590_Bounds
{
    int aValues[4];
};

// 0x000000014102A590
sub_000000014102A590_Bounds* sub_000000014102A590(sub_000000014102A590_Bounds* pBounds)
{
    for (int i = 0; i < 4; ++i)
        pBounds->aValues[i] = 0x7FFFFFFF;
    return pBounds;
}
