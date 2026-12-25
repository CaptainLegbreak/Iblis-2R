extern "C" unsigned long long __cdecl strlen(const char* psz);
#pragma intrinsic(strlen)

int sub_000000014005F740(char* szBuffer, const char* szFormat, ...);   // 0x000000014005F740
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
void sub_00000001407527E0(char* szPath);   // 0x00000001407527E0
// iblis: differs the second argument is not passed here and the body does not read it
extern char g_0000000141D3AA00[672];   // 0x0000000141D3AA00
// iblis: differs one byte of the 0xA8-byte user slots is read here, by the slot number

struct UserSlot_140747F00
{
    unsigned char nFlags;                   // 0x00
    char pad01[0xA8 - 0x01];
};

struct SaveSystem_140747F00
{
    const char* szName;                     // 0x000
    char pad008[0x38 - 0x08];
    char tMountPath[0x378 - 0x38];          // 0x038 (a string)
    int nVirtualUser;                       // 0x378
    char pad37C[0x380 - 0x37C];
    int nMode;                              // 0x380
};

// Mounts the save directory (a virtual user's subfolder when that user is flagged) in the given mode.
// 0x0000000140747F00
int sub_0000000140747F00(SaveSystem_140747F00* pSave, int nMode)
{
    char szPath[0x30C];
    sub_00000001407527E0(szPath);
    long long nUser = pSave->nVirtualUser;
    if ((int)nUser && (((UserSlot_140747F00*)g_0000000141D3AA00)[nUser].nFlags & 0x40))
        sub_000000014005F740(szPath, "%s/VirtualUser%d", szPath, (int)nUser);
    sub_0000000140B57020("SaveSystem", 4, "<>", 0, "Mounting %s at %s in mode %d", pSave->szName, szPath, nMode);
    void* pMountPath = pSave->tMountPath;
    pSave->nMode = nMode;
    unsigned long long nLength = *szPath ? strlen(szPath) : 0;
    ((String_1400357E0*)pMountPath)->assign(szPath, nLength);
    return 0;
}
