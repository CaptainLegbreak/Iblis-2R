#include <windows.h>
struct ScopedLock_140AEDD60
{
    SRWLOCK* pLock;
    explicit ScopedLock_140AEDD60(SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~ScopedLock_140AEDD60() { ReleaseSRWLockExclusive(pLock); }
};
struct KeyMap_140AF7700;
struct Storage_140AEDD60
{
    char unk0x00[0x38];
    int nState;                         // 0x38
    char unk0x3C[0x1C];
    SRWLOCK tLock;                      // 0x58
    char unk0x60[8];
    KeyMap_140AF7700* pKeyMap;          // 0x68
};
extern const char* g_0000000141C2D560[];   // 0x0000000141C2D560
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
unsigned int sub_0000000140AF7700(KeyMap_140AF7700* pKeyMap, int nIndex, unsigned long long* pKey); // 0x140AF7700
unsigned int sub_0000000140AEE330(Storage_140AEDD60* pStorage, unsigned long long nSize); // 0x140AEE330

// 0x140AEDD60
unsigned int sub_0000000140AEDD60(Storage_140AEDD60* pStorage, int nIndex, unsigned long long* pKey)
{
    if (pStorage->nState == 2 || pStorage->nState == 4)
        return 5;
    ScopedLock_140AEDD60 tLock(&pStorage->tLock);
    KeyMap_140AF7700* pKeyMap = pStorage->pKeyMap;
    unsigned int nResult = sub_0000000140AF7700(pKeyMap, nIndex, pKey);
    if (nResult == 16) {
        nResult = sub_0000000140AEE330(pStorage, *pKey >> 30);
        if (nResult)
            return nResult;
        nResult = sub_0000000140AF7700(pKeyMap, nIndex, pKey);
    }
    if (nResult) {
        sub_0000000140B57020("casc", 4, "<>", 0, "Failed to allocate space for key mapping. Error (%u): %s", nResult, g_0000000141C2D560[nResult]);
        if (nResult == 16)
            nResult = 14;
    }
    return nResult;
}
