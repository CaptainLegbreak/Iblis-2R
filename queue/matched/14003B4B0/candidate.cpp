// Dynamic initializer (the compiler's ??__E symbol) of a global critical section followed by a reference-counted
// pointer and a flag, both cleared; registers its destructor (??__F) with atexit. Slot 0x14154E880 is
// InitializeCriticalSection: the object is 0x28 bytes (sizeof(CRITICAL_SECTION) on x64), and the destructor ends by
// deleting it.
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* pCriticalSection);
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152ADF0();   // 0x000000014152ADF0

struct LockedSharedPointer
{
    char aCriticalSection[0x28];   // +0x00
    void* pShared;                 // +0x28
    bool bFlag;                    // +0x30
};
extern LockedSharedPointer g_0000000141D3A110;   // 0x0000000141D3A110

// 0x000000014003B4B0
void sub_000000014003B4B0()
{
    InitializeCriticalSection(g_0000000141D3A110.aCriticalSection);
    g_0000000141D3A110.pShared = nullptr;
    g_0000000141D3A110.bFlag = false;
    atexit(sub_000000014152ADF0);
}
