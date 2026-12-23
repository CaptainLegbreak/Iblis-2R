#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_00000001409AB290Strc
{
    char pad0[0x1B04];
    long volatile nRefCount;
};

struct Member_00000001415BD600;
void sub_00000001409A3370(Member_00000001415BD600* pThis);   // 0x00000001409A3370
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern _RTL_SRWLOCK g_0000000141E530D8;   // 0x0000000141E530D8
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E53040;   // 0x0000000141E53040

// 0x00000001409AB290
void sub_00000001409AB290(sub_00000001409AB290Strc* p)
{
    if (_InterlockedExchangeAdd(&p->nRefCount, -1) == 1 && p)
    {
        sub_00000001409A3370((Member_00000001415BD600*)p);
        AcquireSRWLockExclusive(&g_0000000141E530D8);
        sub_0000000140BC8180(&g_0000000141E53040, (char*)p);
        ReleaseSRWLockExclusive(&g_0000000141E530D8);
    }
}
