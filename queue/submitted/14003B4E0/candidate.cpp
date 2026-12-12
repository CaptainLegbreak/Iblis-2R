// Dynamic initializer (the compiler's ??__E symbol) of a global critical section followed by a reference-counted
// pointer and a flag, both cleared; registers its destructor (??__F) with atexit. Slot 0x1415DC8B8 is
// InitializeCriticalSection: the object is 0x28 bytes (sizeof(CRITICAL_SECTION) on x64), and the destructor ends by
// deleting it.
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* pCriticalSection);
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B94A0();   // 0x00000001415B94A0

struct LockedSharedPointer
{
    char aCriticalSection[0x28];   // +0x00
    void* pShared;                 // +0x28
    bool bFlag;                    // +0x30
};
extern LockedSharedPointer g_0000000141E29358;   // 0x0000000141E29358

// 0x000000014003B4E0
void sub_000000014003B4E0()
{
    InitializeCriticalSection(g_0000000141E29358.aCriticalSection);
    g_0000000141E29358.pShared = nullptr;
    g_0000000141E29358.bFlag = false;
    atexit(sub_00000001415B94A0);
}
