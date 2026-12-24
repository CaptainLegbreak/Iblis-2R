// 0x0000000140296A30
int sub_0000000140296A30(const unsigned short* pA, const unsigned short* pB)
{
    if (*pA > *pB)
        return 1;
    return *pA < *pB ? -1 : 0;
}
