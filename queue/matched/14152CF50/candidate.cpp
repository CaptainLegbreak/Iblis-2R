extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Object_14152CF50
{
    char unk0x00[0x4688];
    volatile long nRefs;                    // 0x4688
};

extern Object_14152CF50* g_0000000141D5F9C0;   // 0x0000000141D5F9C0
extern _RTL_SRWLOCK g_0000000141D5F998;   // 0x0000000141D5F998
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D5F900;   // 0x0000000141D5F900
void sub_0000000140874E90(Object_14152CF50* pObject);   // 0x0000000140874E90
void sub_0000000140B4DDE0(void* pList, char* pEntry);   // 0x0000000140B4DDE0

// Drops the global object's reference; the last one destroys it and returns its memory to the shared pool.
// 0x000000014152CF50
void sub_000000014152CF50()
{
    Object_14152CF50* pObject = g_0000000141D5F9C0;
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
    {
        sub_0000000140874E90(pObject);
        AcquireSRWLockExclusive(&g_0000000141D5F998);
        sub_0000000140B4DDE0(&g_0000000141D5F900, reinterpret_cast<char*>(pObject));
        ReleaseSRWLockExclusive(&g_0000000141D5F998);
    }
}
