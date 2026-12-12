// 0x00000001407C3BD0
unsigned long long sub_00000001407C3BD0(const void* pHasher, const unsigned char* pBegin, const unsigned char* pEnd)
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
