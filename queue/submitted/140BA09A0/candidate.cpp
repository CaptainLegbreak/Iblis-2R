extern "C" int* __cdecl _errno();
extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
extern "C" char* __cdecl strcpy(char* szDest, const char* szSrc);
#pragma intrinsic(strcpy)

int sub_0000000140B966C0(char* pBuffer, unsigned long long nCapacity, const char* szFormat, ...);   // 0x0000000140B966C0

// Formats an IPv4 address in dotted-decimal form; fails with ENOSPC when the text does not fit the buffer.
inline const char* InetNtop4_140BA09A0(const unsigned char* pSrc, char* pDst, unsigned long long nSize)
{
    char szTmp[sizeof("255.255.255.255")];
    szTmp[0] = '\0';
    sub_0000000140B966C0(szTmp, sizeof(szTmp), "%d.%d.%d.%d", pSrc[0], pSrc[1], pSrc[2], pSrc[3]);
    unsigned long long nLen = strlen(szTmp);
    if (nLen == 0 || nLen >= nSize)
    {
        *_errno() = 28;
        return nullptr;
    }
    strcpy(pDst, szTmp);
    return pDst;
}

// inet_ntop for IPv4 only: any other family fails with WSAEAFNOSUPPORT.
// 0x0000000140BA09A0
const char* sub_0000000140BA09A0(int nFamily, const void* pSrc, char* pDst, unsigned long long nSize)
{
    switch (nFamily)
    {
    case 2:
        return InetNtop4_140BA09A0((const unsigned char*)pSrc, pDst, nSize);
    default:
        *_errno() = 10047;
        return nullptr;
    }
}
