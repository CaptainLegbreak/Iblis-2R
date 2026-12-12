// 0x00000001402E09A0
int sub_00000001402E09A0(const unsigned short* pA, const unsigned short* pB)
{
    if (*pA > *pB)
        return 1;
    return *pA < *pB ? -1 : 0;
}
