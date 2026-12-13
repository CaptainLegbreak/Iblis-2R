extern "C" unsigned long long strlen(const char* pString);
void* sub_00000001415885BC(unsigned long long nCount, unsigned long long nSize);   // 0x00000001415885BC
[[noreturn]] void sub_0000000141547364();   // 0x0000000141547364

// Duplicates a string into zeroed memory; fails hard when out of memory.
// 0x0000000141451D50
char* sub_0000000141451D50(const char* pString)
{
    unsigned long long nLength = strlen(pString) + 1;
    char* pCopy = (char*)sub_00000001415885BC(nLength, 1);
    if (!pCopy)
        sub_0000000141547364();
    char* pOut = pCopy;
    while (nLength--)
        *pOut++ = *pString++;
    return pCopy;
}
