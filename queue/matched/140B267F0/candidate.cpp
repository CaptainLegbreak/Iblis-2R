// Compares the running Windows version against nMajor.nMinor (and service pack 0.0) with the given comparison
// (0 less, 1 less or equal, 2 equal, 3 greater or equal, 4 greater) on an NT platform, through VerifyVersionInfoA.
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
typedef unsigned long long DWORDLONG;
typedef int BOOL;

struct _OSVERSIONINFOEXA
{
    DWORD dwOSVersionInfoSize;
    DWORD dwMajorVersion;
    DWORD dwMinorVersion;
    DWORD dwBuildNumber;
    DWORD dwPlatformId;
    char szCSDVersion[128];
    WORD wServicePackMajor;
    WORD wServicePackMinor;
    WORD wSuiteMask;
    BYTE wProductType;
    BYTE wReserved;
};

extern "C" __declspec(dllimport) DWORDLONG __stdcall VerSetConditionMask(DWORDLONG ConditionMask, DWORD TypeMask, BYTE Condition);
extern "C" __declspec(dllimport) BOOL __stdcall VerifyVersionInfoA(_OSVERSIONINFOEXA* lpVersionInformation, DWORD dwTypeMask, DWORDLONG dwlConditionMask);

// 0x0000000140B267F0
bool sub_0000000140B267F0(int nMajor, int nMinor, int nUnused, int nComparison)
{
    bool bResult = false;
    BYTE nVersionCondition;
    BYTE nServicePackCondition;
    switch (nComparison)
    {
    case 0:
        nVersionCondition = 4;
        nServicePackCondition = 5;
        break;
    case 1:
        nVersionCondition = 5;
        nServicePackCondition = 5;
        break;
    case 2:
        nVersionCondition = 1;
        nServicePackCondition = 3;
        break;
    case 3:
        nVersionCondition = 3;
        nServicePackCondition = 3;
        break;
    case 4:
        nVersionCondition = 2;
        nServicePackCondition = 3;
        break;
    default:
        return false;
    }

    _OSVERSIONINFOEXA tInfo = {};
    tInfo.dwOSVersionInfoSize = sizeof(tInfo);
    tInfo.dwMajorVersion = nMajor;
    tInfo.dwMinorVersion = nMinor;
    tInfo.dwPlatformId = 2;

    DWORDLONG nMask = VerSetConditionMask(0, 2, nVersionCondition);
    nMask = VerSetConditionMask(nMask, 1, nVersionCondition);
    nMask = VerSetConditionMask(nMask, 0x20, nServicePackCondition);
    nMask = VerSetConditionMask(nMask, 0x10, nServicePackCondition);
    nMask = VerSetConditionMask(nMask, 8, 1);
    if (VerifyVersionInfoA(&tInfo, 0x33, nMask))
        bResult = true;
    return bResult;
}
