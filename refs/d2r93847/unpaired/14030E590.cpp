// Based on Iblis-Codex DATATBLS_GetObjectDebugName (Source/D2Common/DATATBLS/DataTbls.cpp).
#include "D2Assert.h"

struct D2ObjectsTxt
{
    unsigned char pad0x00[0x42];
    char szName[1];                     // +0x42
};

const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);                  // 0x000000014038FD00
void sub_0000000141227A80(char* szDest, unsigned long long nDestSize, const char* szSource, unsigned long long nCount);   // 0x0000000141227A80
int sub_0000000140080DA0(char* szDest, unsigned long long nCount, const char* szFormat, ...);    // 0x0000000140080DA0

// 0x000000014030E590
void DATATBLS_GetObjectDebugName(unsigned char nDataFlag, char* szBuffer, int nLength, int nObjectId)
{
    if (nLength <= 0)
        return;

    const D2ObjectsTxt* pRecord = DATATBLS_GetObjectsTxtRecord(nDataFlag, nObjectId);
    if (pRecord && pRecord->szName[0])
    {
        sub_0000000141227A80(szBuffer, 32, pRecord->szName, nLength);
        return;
    }

    sub_0000000140080DA0(szBuffer, nLength, "object %d", nObjectId);
}
