struct D2Entry140973320Strc
{
    int n0;                             // 0x00
    unsigned int nKey;                  // 0x04
};

// Orders two entries by key.
// 0x0000000140973320
int sub_0000000140973320(D2Entry140973320Strc** ppLeft, D2Entry140973320Strc** ppRight)
{
    unsigned int nLeft = (*ppLeft)->nKey;
    unsigned int nRight = (*ppRight)->nKey;
    if (nLeft > nRight)
    {
        return 1;
    }

    return nLeft < nRight ? -1 : 0;
}
