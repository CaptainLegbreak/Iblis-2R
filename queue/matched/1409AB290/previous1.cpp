struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct sub_00000001409AB290Strc
{
    char pad0[0x1B04];
    long volatile nRefCount;
};

void sub_00000001409A3370(sub_00000001409AB290Strc* p);   // 0x00000001409A3370
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern _RTL_SRWLOCK g_0000000141E530D8;   // 0x0000000141E530D8
extern char g_0000000141E53040[];   // 0x0000000141E53040

// 0x00000001409AB290
void sub_00000001409AB290(sub_00000001409AB290Strc* p)
{
    if (_InterlockedExchangeAdd(&p->nRefCount, -1) == 1 && p)
    {
        sub_00000001409A3370(p);
        AcquireSRWLockExclusive(&g_0000000141E530D8);
        sub_0000000140BC8180(g_0000000141E53040, (char*)p);
        ReleaseSRWLockExclusive(&g_0000000141E530D8);
    }
}
