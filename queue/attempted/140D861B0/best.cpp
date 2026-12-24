// 0x0000000140D861B0
void sub_0000000140D861B0(int* pDest, const int* pSource)
{
    for (int i = 0; i < 2; ++i)
    {
        for (int j = 0; j < 8; ++j)
            pDest[j] = pSource[j];
        pDest += 8;
        pSource += 8;
    }
}
