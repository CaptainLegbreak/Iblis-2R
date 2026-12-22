
#include <string.h>
#include <algorithm>
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

void* sub_0000000140BBD990(void* pTable, long long nKind, long long nId); // 0x0000000140BBD990
// iblis: differs this caller forwards both arguments as full 64-bit registers (mov r8, rbx / mov rdx, rsi), so they are declared 64-bit here

struct sub_000000014064B710_Object
{
    char aUnk00[0x20];
    void* pTable;       // 0x20
    _RTL_SRWLOCK tLock; // 0x28
};

struct Registry_14064ACE0;
struct Control_140BBD210;
void sub_0000000140BBDAF0(Control_140BBD210* p0, void* p1);   // 0x0000000140BBDAF0
// 0x000000014064B670
void* sub_000000014064B670(sub_000000014064B710_Object* pObject, void* pOld, unsigned long long nSize, long long nKind)
{
    AcquireSRWLockExclusive(&pObject->tLock);
    struct { void* v; } pNewHeld;   // non-original: a one-member struct decides the register
    pNewHeld.v = sub_0000000140BBD990(pObject->pTable, nKind, nSize);
    if (pNewHeld.v && pOld)
    {
        unsigned long long nOld = static_cast<unsigned long long*>(pOld)[-1] & ~3ULL;
        nSize = (std::min)(nSize, nOld);
        memcpy(pNewHeld.v, pOld, nSize);
        sub_0000000140BBDAF0((Control_140BBD210*)(static_cast<Registry_14064ACE0*>(pObject->pTable)), pOld);
    }
    ReleaseSRWLockExclusive(&pObject->tLock);
    return pNewHeld.v;
}
