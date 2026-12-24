// 0x0000000140753000
unsigned long long sub_0000000140753000(const void* pHasher, const unsigned char* pBegin, const unsigned char* pEnd)
{
    unsigned long long nValue = 0xCBF29CE484222325ULL;
    unsigned long long nCount = pEnd - pBegin;
    for (unsigned long long i = 0; i < nCount; ++i)
    {
        nValue ^= pBegin[i];
        nValue *= 0x100000001B3ULL;
    }
    return nValue;
}
