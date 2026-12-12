// 0x000000014154E954
int sub_000000014154E954(const unsigned short* pFirst1, const unsigned short* pLast1, const unsigned short* pFirst2, const unsigned short* pLast2)
{
    for (; pFirst1 != pLast1; ++pFirst1, ++pFirst2)
    {
        if (pFirst2 == pLast2)
        {
            break;
        }
        if (*pFirst1 < *pFirst2)
        {
            return -1;
        }
        if (*pFirst1 > *pFirst2)
        {
            return 1;
        }
    }
    return pFirst2 != pLast2 ? -1 : (pFirst1 != pLast1 ? 1 : 0);
}
