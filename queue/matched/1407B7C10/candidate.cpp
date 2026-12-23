extern "C" unsigned long long __cdecl strlen(const char* psz);
#pragma intrinsic(strlen)
extern "C" long __cdecl _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

int sub_0000000140064500(char* szBuffer, const char* szFormat, ...);   // 0x0000000140064500
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_00000001407C33B0(char* szPath);   // 0x00000001407C33B0
extern char g_0000000141E29C80[672];   // 0x0000000141E29C80

struct UserSlot_1407B7C10
{
    unsigned char nFlags;                   // 0x00
    char pad01[0xA8 - 0x01];
};

struct SaveSystem_1407B7C10
{
    const char* szName;                     // 0x000
    char pad008[0x38 - 0x08];
    char tMountPath[0x378 - 0x38];          // 0x038 (a string)
    int nVirtualUser;                       // 0x378
    char pad37C[0x380 - 0x37C];
    long volatile nMode;                    // 0x380
};

// Mounts the save directory (a virtual user's subfolder when that user is flagged) in the given mode.
// 0x00000001407B7C10
int sub_00000001407B7C10(SaveSystem_1407B7C10* pSave, int nMode)
{
    char szPath[0x30C];
    sub_00000001407C33B0(szPath);
    long long nUser = pSave->nVirtualUser;
    if ((int)nUser && (((UserSlot_1407B7C10*)g_0000000141E29C80)[nUser].nFlags & 0x40))
        sub_0000000140064500(szPath, "%s/VirtualUser%d", szPath, (int)nUser);
    sub_0000000140BD1C10("SaveSystem", 4, "<>", 0, "Mounting %s at %s in mode %d", pSave->szName, szPath, nMode);
    _InterlockedExchange(&pSave->nMode, nMode);
    void* pMountPath = pSave->tMountPath;
    unsigned long long nLength = *szPath ? strlen(szPath) : 0;
    ((String_140035890*)pMountPath)->assign(szPath, nLength);
    return 0;
}
