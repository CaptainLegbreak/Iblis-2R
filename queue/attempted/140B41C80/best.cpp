// 0x0000000140B41C80  does "<dir>/<hex of the 16-byte key>.index" exist?
#include <string.h>
void sub_0000000140BC60B0(void* a0, void* a1, void* a2, int a3);   // 0x0000000140BC60B0
void sub_0000000140BC6E70(char* pTarget, int nMessage, char const* pContext, char const* pData);   // 0x0000000140BC6E70
unsigned long sub_0000000140BC6340(const char* path);   // 0x0000000140BC6340
extern const int g_000000014165C98C;   // 0x000000014165C98C

// 0x0000000140B41C80
bool sub_0000000140B41C80(const char* szDir, void* pKey)
{
    char szPath[0x30C];
    unsigned int nLength = (unsigned int)strlen(szDir);
    if (nLength && szDir[nLength - 1] != '/' && szDir[nLength - 1] != '\\')
        ++nLength;
    if (nLength + 0x26 >= 0x30C)
    {
        szPath[0] = 0;
    }
    else
    {
        char szName[0x27];
        sub_0000000140BC60B0(szName, (void*)0x27, pKey, 16);
        memcpy(szName + 32, ".index", 7);
        sub_0000000140BC6E70(szPath, 0x30C, szDir, szName);
    }
    return sub_0000000140BC6340(szPath) != (unsigned long)g_000000014165C98C;
}
