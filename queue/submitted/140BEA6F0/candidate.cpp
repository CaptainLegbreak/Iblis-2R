// 0x0000000140BEA6F0
int sub_0000000140BEA6F0(const unsigned long long* pA, const unsigned long long* pB)
{
    if (*pA > *pB)
        return 1;
    return *pA < *pB ? -1 : 0;
}
