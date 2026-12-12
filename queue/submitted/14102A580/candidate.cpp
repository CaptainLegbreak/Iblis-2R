struct sub_000000014102A580_Bounds
{
    int aValues[4];
};

// 0x000000014102A580
sub_000000014102A580_Bounds* sub_000000014102A580(sub_000000014102A580_Bounds* pBounds)
{
    for (int i = 0; i < 4; ++i)
        pBounds->aValues[i] = (int)0x80000000;
    return pBounds;
}
