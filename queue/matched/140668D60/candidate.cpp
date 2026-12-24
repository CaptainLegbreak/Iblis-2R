// Buckets a value by mode: mode 0 by thresholds, modes 1 and 2 fixed, anything else 5.
// 0x0000000140668D60
int sub_0000000140668D60(float fValue, int nMode)
{
    switch (nMode)
    {
    case 0:
        if (0.0f > fValue)
            return 5;
        if (0.375f > fValue)
            return 0;
        if (0.625f > fValue)
            return 1;
        if (0.875f > fValue)
            return 2;
        return 5;
    case 1:
        return 3;
    case 2:
        return 4;
    }
    return 5;
}
