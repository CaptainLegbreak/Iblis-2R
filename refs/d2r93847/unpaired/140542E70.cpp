// Monster.cpp: nValue * nMultiplier in 20.12 fixed point, shifting first when the product would overflow.

// 0x0000000140542E70
int sub_0000000140542E70(int nValue, int nMultiplier)
{
    if (nMultiplier)
    {
        if (nValue > 0x7FFFFFFF / nMultiplier)
        {
            return (nValue >> 12) * nMultiplier;
        }

        return (nValue * nMultiplier) >> 12;
    }

    return 0;
}
