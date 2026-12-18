// Maps the kind to its type character: 0 gives 0, 1 gives 'B'; anything else trips the debug check and gives 0.

void sub_000000014121BCA0(bool bCondition);   // 0x000000014121BCA0

// 0x000000014121C540
char sub_000000014121C540(int nKind)
{
    switch (nKind)
    {
    case 0:
        return 0;
    case 1:
        return 'B';
    default:
        sub_000000014121BCA0(false);
        return 0;
    }
}
