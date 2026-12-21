#include <malloc.h>
#include <cstring>

typedef unsigned long DWORD;
typedef int BOOL;
typedef wchar_t WCHAR;

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, DWORD dwFlags, const char* lpMultiByteStr, int cbMultiByte, WCHAR* lpWideCharStr, int cchWideChar);
extern "C" __declspec(dllimport) DWORD __stdcall GetFileAttributesW(const WCHAR* lpFileName);
extern "C" __declspec(dllimport) BOOL __stdcall CreateDirectoryW(const WCHAR* lpPathName, void* lpSecurityAttributes);
extern "C" __declspec(dllimport) DWORD __stdcall GetLastError();

extern const int g_000000014165C98C;   // 0x000000014165C98C

inline int ComparePrefix(const char* szString, const char* szPrefix, size_t nCount)
{
    while (nCount)
    {
        int nChar = (unsigned char)*szString++;
        --nCount;
        int nPrefixChar = (unsigned char)*szPrefix++;
        if (!nChar || nChar != nPrefixChar)
        {
            return nChar - nPrefixChar;
        }
    }
    return 0;
}

// 0x0000000140BC7800
DWORD sub_0000000140BC7800(const char* szPath, bool bCreateParents)
{
    WCHAR* wszPath = (WCHAR*)_alloca((strlen(szPath) + 1) * sizeof(WCHAR));
    MultiByteToWideChar(65001, 0, szPath, -1, wszPath, 0x3FFFFFFF);

    if (bCreateParents)
    {
        WCHAR* pCursor;
        if (szPath[0] == '/' || szPath[0] == '\\'
            || (szPath[0] && szPath[1] == ':' && (szPath[2] == '/' || szPath[2] == '\\')))
        {
            pCursor = wszPath + 3;
        }
        else
        {
            pCursor = wszPath;
        }

        bool bNetworkPath = !ComparePrefix(szPath, "\\\\", 2) || !ComparePrefix(szPath, "//", 2);
        bool bFirst = true;
        for (WCHAR wc = *pCursor; wc; wc = *++pCursor)
        {
            if ((wc == L'/' || wc == L'\\') && pCursor[1])
            {
                if (!bFirst || !bNetworkPath)
                {
                    *pCursor = 0;
                    DWORD dwAttributes = GetFileAttributesW(wszPath);
                    if (dwAttributes == 0xFFFFFFFF || !(dwAttributes & 0x10))
                    {
                        if (!CreateDirectoryW(wszPath, nullptr) && GetLastError() != 0xB7)
                        {
                            return GetLastError();
                        }
                    }
                    *pCursor = wc;
                }
                bFirst = false;
            }
        }
    }

    if (CreateDirectoryW(wszPath, nullptr))
    {
        return g_000000014165C98C;
    }

    DWORD dwError = GetLastError();
    if (bCreateParents && dwError == 0xB7)
    {
        return g_000000014165C98C;
    }
    return dwError;
}
