// 0x0000000140E0A480
void sub_0000000140E0A480(int* pDest, const int* pSource)
{
    for (int i = 0; i < 2; ++i)
    {
        for (int j = 0; j < 8; ++j)
            pDest[j] = pSource[j];
        pDest += 8;
        pSource += 8;
    }
}
