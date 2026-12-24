#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140938640Strc
{
    char pad0[0x1B04];
    long volatile nRefCount;
};

struct Member_000000014152EE60;
void sub_0000000140930730(Member_000000014152EE60* pThis);   // 0x0000000140930730
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
extern _RTL_SRWLOCK g_0000000141D63E28;   // 0x0000000141D63E28
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D63D90;   // 0x0000000141D63D90

// 0x0000000140938640
void sub_0000000140938640(sub_0000000140938640Strc* p)
{
    if (_InterlockedExchangeAdd(&p->nRefCount, -1) == 1 && p)
    {
        sub_0000000140930730((Member_000000014152EE60*)p);
        AcquireSRWLockExclusive(&g_0000000141D63E28);
        sub_0000000140B4DDE0(&g_0000000141D63D90, (char*)p);
        ReleaseSRWLockExclusive(&g_0000000141D63E28);
    }
}
