struct String_140752950
{
    union { char szBuf[16]; char* pPtr; };
    unsigned long long nSize;
    unsigned long long nCapacity;
    char* sub_0000000140752950(unsigned long long nIndex);
};

// 0x0000000140752950
char* String_140752950::sub_0000000140752950(unsigned long long nIndex)
{
    return (nCapacity >= 16 ? pPtr : szBuf) + nIndex;
}
