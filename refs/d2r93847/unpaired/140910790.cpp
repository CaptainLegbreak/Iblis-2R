// Picks a tier from a count (thresholds 4/8/12 in mode 1, else 5/10/15; tiers 0..3), moves non-zero tiers up by 3
// when the alternate flag is set, and forwards the tier and the mode to 0x1409103E0 (tail call).

int sub_00000001409103E0(void* pObject, int nTier, unsigned char nMode);   // 0x00000001409103E0

// 0x0000000140910790
int sub_0000000140910790(void* pObject, int nCount, int bAlternate, unsigned char nMode)
{
    int nTier;
    if (nMode != 1)
    {
        if (nCount < 5)
        {
            nTier = 0;
        }
        else if (nCount < 10)
        {
            nTier = 1;
        }
        else
        {
            nTier = (nCount >= 15) + 2;
        }
    }
    else
    {
        if (nCount < 4)
        {
            nTier = 0;
        }
        else if (nCount < 8)
        {
            nTier = 1;
        }
        else
        {
            nTier = (nCount >= 12) + 2;
        }
    }

    if (bAlternate && nTier)
    {
        nTier += 3;
    }
    return sub_00000001409103E0(pObject, nTier, nMode);
}
