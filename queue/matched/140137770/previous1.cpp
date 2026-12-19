extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

int sub_000000014013E1B0(const char* szSource, int nUnknown, char* szDest, int nDestSize, void* pUnknown, int nFlags);   // 0x000000014013E1B0

// Copies szSource into the 256-byte buffer szDest. Text types 6, 7, 9 and 12 go through the converter; any other type
// is copied as is, cut to 255 characters. Returns whether it succeeded.
// 0x0000000140137770
bool sub_0000000140137770(char* szDest, const char* szSource, int nType)
{
    if (nType == 6 || nType == 7 || nType == 9 || nType == 12)
        return sub_000000014013E1B0(szSource, 0, szDest, 0x100, 0, 13) == 0;

    unsigned long long nLength = strlen(szSource);
    unsigned long long nCopy = nLength < 0xFF ? nLength : 0xFF;
    memcpy(szDest, szSource, nCopy);
    szDest[nCopy] = 0;
    return true;
}
