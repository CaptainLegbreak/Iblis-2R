#include <windows.h>
struct ScopedLock_140B67CD0
{
    SRWLOCK* pLock;
    explicit ScopedLock_140B67CD0(SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~ScopedLock_140B67CD0() { ReleaseSRWLockExclusive(pLock); }
};
struct KeyMap_140B71670;
struct Storage_140B67CD0
{
    char unk0x00[0x38];
    int nState;                         // 0x38
    char unk0x3C[0x1C];
    SRWLOCK tLock;                      // 0x58
    char unk0x60[8];
    KeyMap_140B71670* pKeyMap;          // 0x68
};
extern const char* g_0000000141D1C710[];   // 0x0000000141D1C710
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
unsigned int sub_0000000140B71670(KeyMap_140B71670* pKeyMap, int nIndex, unsigned long long* pKey); // 0x140B71670
unsigned int sub_0000000140B682A0(Storage_140B67CD0* pStorage, unsigned long long nSize); // 0x140B682A0

// 0x140B67CD0
unsigned int sub_0000000140B67CD0(Storage_140B67CD0* pStorage, int nIndex, unsigned long long* pKey)
{
    if (pStorage->nState == 2 || pStorage->nState == 4)
        return 5;
    ScopedLock_140B67CD0 tLock(&pStorage->tLock);
    KeyMap_140B71670* pKeyMap = pStorage->pKeyMap;
    unsigned int nResult = sub_0000000140B71670(pKeyMap, nIndex, pKey);
    if (nResult == 16) {
        nResult = sub_0000000140B682A0(pStorage, *pKey >> 30);
        if (nResult)
            return nResult;
        nResult = sub_0000000140B71670(pKeyMap, nIndex, pKey);
    }
    if (nResult) {
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to allocate space for key mapping. Error (%u): %s", nResult, g_0000000141D1C710[nResult]);
        if (nResult == 16)
            nResult = 14;
    }
    return nResult;
}
