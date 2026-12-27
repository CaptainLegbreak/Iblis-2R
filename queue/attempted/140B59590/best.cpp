// SRegLoadValue (Storm SREG.CPP): reads a number from the registry, from the user's keys first and then the machine's.
#include <string.h>
#include <windows.h>

unsigned long long sub_00000001401F33B0(char* pBuffer, const char* pText, unsigned long long nSize);   // 0x00000001401F33B0
long sub_0000000140B591C0(HKEY hRoot, const char* szPath, const char* szValueName, int nUnused, unsigned long* pnType, unsigned char* pData, unsigned long nData, unsigned long* pnData);   // 0x0000000140B591C0

static __declspec(thread) int g_LastError_140B59590;

inline void SetLastError_140B59590(int nError)
{
    g_LastError_140B59590 = nError;
    SetLastError(nError);
}

inline void BuildKeyName(char* szPath, const char* szKeyName)
{
    memcpy(szPath, "Software\\Blizzard Entertainment\\", 0x20);
    szPath[0x20] = 0;
    sub_00000001401F33B0(szPath, szKeyName, 0x104);
}

inline bool LoadRegistryEntry(const char* szKeyName, const char* szValueName, int nFlags, unsigned long* pnType, unsigned char* pData, unsigned long nData, unsigned long* pnData)
{
    char szPath[0x104];
    BuildKeyName(szPath, szKeyName);
    long nError = sub_0000000140B591C0(HKEY_CURRENT_USER, szPath, szValueName, nFlags, pnType, pData, nData, pnData);
    if (nError)
        nError = sub_0000000140B591C0(HKEY_LOCAL_MACHINE, szPath, szValueName, nFlags, pnType, pData, nData, pnData);
    if (nError)
    {
        SetLastError(nError);
        return false;
    }
    return true;
}

// 0x0000000140B59590
bool SRegLoadValue(const char* szKeyName, const char* szValueName, unsigned int dwFlags, unsigned int* pValue)
{
    if (!szValueName || !pValue)
    {
        SetLastError_140B59590(ERROR_INVALID_PARAMETER);
        return false;
    }
    unsigned long nData = 0;
    unsigned long nType = REG_DWORD;
    unsigned char aData[0x100];
    if (!LoadRegistryEntry("Internal", szValueName, dwFlags, &nType, aData, 0x100, &nData))
        return false;
    if (nType != REG_DWORD)
        return false;
    *pValue = *(unsigned int*)aData;
    return true;
}
