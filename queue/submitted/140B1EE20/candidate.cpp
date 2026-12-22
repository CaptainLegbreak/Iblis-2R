// 0x0000000140B1EE20  resolve a file name to a path that exists, trying the search directories and then the name as given
#include <string.h>

bool sub_0000000140BC6280(const char* szPath);   // 0x0000000140BC6280
void sub_0000000140B1ECC0(const char* szName, char* pOut, unsigned long long nOutSize, int bAlternate);   // 0x0000000140B1ECC0

static inline unsigned long long StrCopy_140B1EE20(char* szDest, const char* szSource, unsigned long long nRoom)
{
    unsigned long long n = strlen(szSource);
    if (nRoom)
    {
        unsigned long long nCopy = n < nRoom - 1 ? n : nRoom - 1;
        memcpy(szDest, szSource, nCopy);
        szDest[nCopy] = 0;
    }
    return n;
}

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param2_140B1EE20 { char* value; };
// 0x0000000140B1EE20
int sub_0000000140B1EE20(const char* szName, unsigned int nFlags, Param2_140B1EE20 pOut_p, unsigned long long nOutSize)
{
    char*& pOut = pOut_p.value;
    char aLocal[0x104];
    int nResult = 0;
    unsigned long long nSize = pOut ? nOutSize : sizeof(aLocal);
    char* pBuffer = pOut ? pOut : aLocal;
    if (nFlags & 3)
    {
        if (nFlags & 2)
        {
            sub_0000000140B1ECC0(szName, pBuffer, nSize, 1);
            nResult = sub_0000000140BC6280(pBuffer);
        }
        if (!nResult && (nFlags & 1))
        {
            if (szName[0] == '\\' || szName[0] == '/' || strstr(szName, ":\\") || strstr(szName, ":/") || strstr(szName, "\\\\"))
            {
                StrCopy_140B1EE20(pBuffer, szName, nSize);
            }
            else
            {
                sub_0000000140B1ECC0(szName, pBuffer, nSize, 0);
            }
            nResult = sub_0000000140BC6280(pBuffer);
        }
    }
    return nResult;
}
