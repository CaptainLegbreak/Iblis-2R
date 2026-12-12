struct D2Entry1409E5F30Strc
{
    int n0;                             // 0x00
    unsigned int nKey;                  // 0x04
};

// Orders two entries by key.
// 0x00000001409E5F30
int sub_00000001409E5F30(D2Entry1409E5F30Strc** ppLeft, D2Entry1409E5F30Strc** ppRight)
{
    unsigned int nLeft = (*ppLeft)->nKey;
    unsigned int nRight = (*ppRight)->nKey;
    if (nLeft > nRight)
    {
        return 1;
    }

    return nLeft < nRight ? -1 : 0;
}
