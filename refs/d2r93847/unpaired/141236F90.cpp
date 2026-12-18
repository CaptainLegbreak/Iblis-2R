// Maps 0 to 0, 1 to 0x7A, 2 to 0x57 and anything else to 1.

// 0x0000000141236F90
int sub_0000000141236F90(int nValue)
{
    switch (nValue)
    {
    case 0:
        return 0;
    case 1:
        return 0x7A;
    case 2:
        return 0x57;
    default:
        return 1;
    }
}
