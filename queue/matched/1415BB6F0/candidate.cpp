extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Object_1415BB6F0
{
    char unk0x00[0x4688];
    volatile long nRefs;                    // 0x4688
};

extern Object_1415BB6F0* g_0000000141E4EC70;   // 0x0000000141E4EC70
extern _RTL_SRWLOCK g_0000000141E4EC48;   // 0x0000000141E4EC48
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E4EBB0;   // 0x0000000141E4EBB0
// iblis: differs only its address is passed here (the list object that sub_140BC8180 takes as a plain pointer)
void sub_00000001408E62C0(Object_1415BB6F0* pObject);   // 0x00000001408E62C0
void sub_0000000140BC8180(void* pList, char* pEntry);   // 0x0000000140BC8180

// Drops the global object's reference; the last one destroys it and returns its memory to the shared pool.
// 0x00000001415BB6F0
void sub_00000001415BB6F0()
{
    Object_1415BB6F0* pObject = g_0000000141E4EC70;
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
    {
        sub_00000001408E62C0(pObject);
        AcquireSRWLockExclusive(&g_0000000141E4EC48);
        sub_0000000140BC8180(&g_0000000141E4EBB0, reinterpret_cast<char*>(pObject));
        ReleaseSRWLockExclusive(&g_0000000141E4EC48);
    }
}
