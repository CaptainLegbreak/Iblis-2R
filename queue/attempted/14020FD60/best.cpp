int sub_000000014020F240(int* pKind);   // 0x000000014020F240

// True when both kinds are given and are the same object, or both resolve to kind 0 or both to kind 2.
// 0x000000014020FD60
int sub_000000014020FD60(int* pFirst, int* pSecond)
{
    if (!pFirst || !pSecond)
        return 0;
    if (pFirst == pSecond)
        return 1;
    int nFirst = sub_000000014020F240(pFirst);
    int nSecond = sub_000000014020F240(pSecond);
    if (nFirst == 0)
    {
        if (nSecond != 0)
            return 0;
    }
    else if (nFirst == 1)
        return 0;
    else if (nFirst == 2)
    {
        if (nSecond != 2)
            return 0;
    }
    else
        return 0;
    return 1;
}
