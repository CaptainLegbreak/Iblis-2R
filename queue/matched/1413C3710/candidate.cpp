extern "C" unsigned long long strlen(const char* pString);
void* sub_00000001414F9E9C(unsigned long long nCount, unsigned long long nSize);   // 0x00000001414F9E9C
[[noreturn]] void sub_00000001414B8D24();   // 0x00000001414B8D24

// Duplicates a string into zeroed memory; fails hard when out of memory.
// 0x00000001413C3710
char* sub_00000001413C3710(const char* pString)
{
    unsigned long long nLength = strlen(pString) + 1;
    char* pCopy = (char*)sub_00000001414F9E9C(nLength, 1);
    if (!pCopy)
        sub_00000001414B8D24();
    char* pOut = pCopy;
    while (nLength--)
        *pOut++ = *pString++;
    return pCopy;
}
