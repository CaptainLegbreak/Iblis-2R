#include <string.h>

char* sub_000000014156F6E4(const char* pString, int nCharacter);   // 0x000000014156F6E4
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Guid_140BD48A0 { unsigned char aData[16]; };

struct DebugInfo_140BD48A0
{
    char szName[0x40];                      // 0x00
    Guid_140BD48A0 tGuid;                   // 0x40
    unsigned int nAge;                      // 0x50
    unsigned int nTimestamp;                // 0x54
};
struct Rsds_140BD48A0
{
    unsigned int nSignature;                // 0x00
    Guid_140BD48A0 tGuid;                   // 0x04
    unsigned int nAge;                      // 0x14
    char szPath[0x104];                     // 0x18
};
struct Nb10_140BD48A0
{
    unsigned int nSignature;                // 0x00
    unsigned int nOffset;                   // 0x04
    unsigned int nTimestamp;                // 0x08
    unsigned int nAge;                      // 0x0C
    char szPath[0x40];                      // 0x10
};

// The path's part after its last slash or backslash; empty when the array has no terminator.
template <unsigned long long N>
inline const char* GetFileName(const char (&szPath)[N])
{
    if (!memchr(szPath, 0, N))
        return g_00000001415F6C40;
    const char* pSlash = sub_000000014156F6E4(szPath, '/');
    const char* pBackslash = sub_000000014156F6E4(szPath, '\\');
    if (!pSlash || (pBackslash && pSlash < pBackslash))
        pSlash = pBackslash;
    return pSlash ? pSlash + 1 : szPath;
}

inline void CopyText(char* pDest, const char* pText, unsigned long long nSize)
{
    const unsigned long long nText = strlen(pText);
    unsigned long long nLength = nSize - 1;
    if (nText < nLength)
        nLength = nText;
    memcpy(pDest, pText, nLength);
    pDest[nLength] = 0;
}

// Reads the file name, GUID and age from a CodeView record (RSDS or NB10).
// 0x0000000140BD48A0
void sub_0000000140BD48A0(void* pThis, const void* pData, unsigned long long nSize, DebugInfo_140BD48A0* pInfo)
{
    if (nSize < 4)
        return;
    switch (*static_cast<const unsigned int*>(pData))
    {
    case 0x53445352:
        if (nSize >= 0x1C)
        {
            const Rsds_140BD48A0* pRecord = static_cast<const Rsds_140BD48A0*>(pData);
            CopyText(pInfo->szName, GetFileName(pRecord->szPath), sizeof(pInfo->szName));
            pInfo->nAge = pRecord->nAge;
            pInfo->tGuid = pRecord->tGuid;
        }
        break;
    case 0x3031424E:
        if (nSize >= 0x14)
        {
            const Nb10_140BD48A0* pRecord = static_cast<const Nb10_140BD48A0*>(pData);
            pInfo->nTimestamp = pRecord->nTimestamp;
            CopyText(pInfo->szName, GetFileName(pRecord->szPath), sizeof(pInfo->szName));
            pInfo->nAge = pRecord->nAge;
            pInfo->tGuid = Guid_140BD48A0();
        }
        break;
    }
}
