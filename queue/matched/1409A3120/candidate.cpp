struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Pair_1409A3120 { void* pFirst; void* pSecond; };

struct LockGuard_1409A3120
{
    CRITICAL_SECTION* pLock;
    LockGuard_1409A3120(CRITICAL_SECTION* pNewLock) : pLock(pNewLock) { EnterCriticalSection(pLock); }
    ~LockGuard_1409A3120() { LeaveCriticalSection(pLock); }
};

struct Locked_1409A3120
{
    char pad00[0x10];
    CRITICAL_SECTION tLock;                 // 0x10
    char pad38[0x58];
    Pair_1409A3120 tPair;                   // 0x90
};

// 0x00000001409A3120
void sub_00000001409A3120(Locked_1409A3120* pThis, Pair_1409A3120* pOut)
{
    LockGuard_1409A3120 tGuard(&pThis->tLock);
    pOut->pFirst = pThis->tPair.pFirst;
    pOut->pSecond = pThis->tPair.pSecond;
}
