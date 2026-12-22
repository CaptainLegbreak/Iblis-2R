extern "C" unsigned long long __cdecl strlen(const char* pString);
#pragma intrinsic(strlen)
char* sub_000000014156F468(char* pString, int nCharacter);   // 0x000000014156F468

// The length of a path's root: "X:" is 2, "X:\" is 3, a "\\server\share\" root runs through the separator after the
// share (the whole path when there is none), and anything else has no root.
// 0x0000000140BB53F0
unsigned long long sub_0000000140BB53F0(char* szPath)
{
    unsigned long long nLength = strlen(szPath);
    if (nLength < 2)
        return 0;
    char* pCursor = szPath + 1;
    if (szPath[1] == ':')
    {
        if (szPath[2] == '\\' || szPath[2] == '/')
            return 3;
        return 2;
    }
    if ((szPath[0] == '\\' || szPath[0] == '/') && szPath[0] == szPath[1])
    {
        for (unsigned long long n = 2; n; --n)
        {
            if (pCursor)
                pCursor = sub_000000014156F468(pCursor + 1, szPath[0]);
        }
        if (pCursor)
            return pCursor - szPath + 1;
        return nLength;
    }
    return 0;
}
