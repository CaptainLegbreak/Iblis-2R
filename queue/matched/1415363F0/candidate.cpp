extern "C" unsigned long long __cdecl strlen(const char* pString);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(strlen, memcpy)
void* sub_0000000141585E48(unsigned long long nSize);   // 0x0000000141585E48
// iblis: differs this caller allocates nSize bytes and uses the result

// Copies a string (its whole length when nLength is -1) into a new terminated buffer.
// 0x00000001415363F0
char* sub_00000001415363F0(void* pContext, const char* pSource, unsigned int nLength)
{
    if (nLength == (unsigned int)-1)
    {
        nLength = (unsigned int)strlen(pSource);
    }
    char* pCopy = (char*)sub_0000000141585E48(nLength + 1);
    memcpy(pCopy, pSource, nLength);
    pCopy[nLength] = 0;
    return pCopy;
}
