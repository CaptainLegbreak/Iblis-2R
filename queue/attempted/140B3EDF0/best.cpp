#include <string.h>

void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szName);   // 0x0000000140BC6E70
void sub_0000000140BC60B0(void* a0, void* a1, void* a2, int a3);   // 0x0000000140BC60B0
void sub_0000000140BC6CC0(char* pBuffer, int nSize, const char* pText);   // 0x0000000140BC6CC0

// Writes "ab/cd/" from the first two bytes of a content key and the whole key in hexadecimal after it.
inline void FormatKey(char* pText, unsigned int nText, const void* pKey)
{
    if (nText > 0x26)
    {
        sub_0000000140BC60B0(pText + 6, (void*)(unsigned long long)(nText - 6), (void*)pKey, 16);
        pText[0] = pText[6];
        pText[1] = pText[7];
        pText[2] = '/';
        pText[3] = pText[8];
        pText[4] = pText[9];
        pText[5] = '/';
    }
    else if (nText)
        pText[0] = 0;
}

inline unsigned int FolderLength(const char* szFolder)
{
    unsigned int nLength = (unsigned int)strlen(szFolder);
    char c = szFolder[nLength - 1];
    if (c != '/' && c != '\\')
        ++nLength;
    return nLength;
}

// Builds the path of a config file under the storage's folder; the length, or 0 when it does not fit.
// 0x0000000140B3EDF0
unsigned int sub_0000000140B3EDF0(char* szOut, const char* szFolder, const void* pKey)
{
    unsigned int nLength;
    szOut[0] = 0;
    if (szFolder && szFolder[0])
    {
        unsigned int nFolder = (unsigned int)strlen(szFolder);
        char c = szFolder[nFolder - 1];
        if (c != '/' && c != '\\')
            ++nFolder;
        nLength = nFolder + 7;
        if (nLength < 0x30C)
        {
            sub_0000000140BC6E70(szOut, 0x30C, szFolder, "config");
            unsigned int nEnd = (unsigned int)strlen(szOut);
            szOut[nEnd + 1] = 0;
            szOut[nEnd] = '/';
        }
    }
    else
    {
        strcpy(szOut, "config");
        szOut[6] = '/';
        szOut[7] = 0;
        nLength = 7;
    }
    if (nLength + 0x26 < 0x30C)
    {
        FormatKey(szOut + nLength, 0x30C - nLength, pKey);
        sub_0000000140BC6CC0(szOut, 0x30C, szOut);
        return nLength + 0x26;
    }
    szOut[0] = 0;
    return 0;
}
