struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Pair_140A15D30 { void* pFirst; void* pSecond; };

struct LockGuard_140A15D30
{
    CRITICAL_SECTION* pLock;
    LockGuard_140A15D30(CRITICAL_SECTION* pNewLock) : pLock(pNewLock) { EnterCriticalSection(pLock); }
    ~LockGuard_140A15D30() { LeaveCriticalSection(pLock); }
};

struct Locked_140A15D30
{
    char pad00[0x10];
    CRITICAL_SECTION tLock;                 // 0x10
    char pad38[0x58];
    Pair_140A15D30 tPair;                   // 0x90
};

// 0x0000000140A15D30
void sub_0000000140A15D30(Locked_140A15D30* pThis, Pair_140A15D30* pOut)
{
    LockGuard_140A15D30 tGuard(&pThis->tLock);
    pOut->pFirst = pThis->tPair.pFirst;
    pOut->pSecond = pThis->tPair.pSecond;
}
