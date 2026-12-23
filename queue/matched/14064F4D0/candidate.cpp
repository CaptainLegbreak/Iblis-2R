#include <intrin.h>

typedef struct _RTL_SRWLOCK { void* Ptr; } SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK* pLock);

// A shared object's reference counts.
struct RefCount_14064F4D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct Entry_14064F4D0
{
    void* pObject;                          // 0x00
    RefCount_14064F4D0* pRep;               // 0x08
};

struct Vector_1415B6230
{
    Entry_14064F4D0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
};
extern Vector_1415B6230 g_0000000141E28FA0;   // 0x0000000141E28FA0
// iblis: differs only the data and size of the shared vector are needed here
extern SRWLOCK g_0000000141EF68F8;   // 0x0000000141EF68F8
extern volatile char g_0000000141E28F19;   // 0x0000000141E28F19

struct Result_14064F4D0
{
    void* p00;
    void* p08;
    __forceinline Result_14064F4D0() : p00(nullptr), p08(nullptr) {}
};

struct Service_14064F4D0
{
    virtual void Vf00(); virtual void Vf01(); virtual void Vf02(); virtual void Vf03();
    virtual void Vf04(); virtual void Vf05(); virtual void Vf06(); virtual void Vf07();
    virtual void Vf08(); virtual void Vf09(); virtual void Vf10(); virtual void Vf11();
    virtual void Vf12();   // 0x60
};

// A shared pointer to the service held together with its lock.
struct LockedPtr_14064B280
{
    Service_14064F4D0* pObject;             // 0x00
    RefCount_14064F4D0* pRep;               // 0x08
    SRWLOCK* pLock;                         // 0x10
    bool bOwns;                             // 0x18

    __forceinline ~LockedPtr_14064B280()
    {
        if (bOwns)
            ReleaseSRWLockExclusive(pLock);
        if (RefCount_14064F4D0* p = pRep)
        {
            if (_InterlockedExchangeAdd(&p->nUses, -1) == 1)
            {
                p->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&p->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    p->DeleteThis();
            }
        }
    }
};

void sub_000000014064C6D0();   // 0x000000014064C6D0
void sub_000000014064C920();   // 0x000000014064C920
void sub_000000014064B7E0(void* pObject, Result_14064F4D0* pResult);   // 0x000000014064B7E0
LockedPtr_14064B280* sub_000000014064A880(LockedPtr_14064B280* pResult);   // 0x000000014064A880

// Runs one update unless one is already running: two prepare steps, a pass over every
// registered entry under the lock, then slot 12 of the locked service.
// 0x000000014064F4D0
bool sub_000000014064F4D0()
{
    if (_InterlockedExchange8(&g_0000000141E28F19, 1))
        return false;
    sub_000000014064C6D0();
    sub_000000014064C920();
    AcquireSRWLockExclusive(&g_0000000141EF68F8);
    Entry_14064F4D0* pEnd = g_0000000141E28FA0.pData + g_0000000141E28FA0.nSize;
    for (Entry_14064F4D0* p = g_0000000141E28FA0.pData; p != pEnd; ++p)
    {
        Result_14064F4D0 tResult;
        sub_000000014064B7E0(p->pObject, &tResult);
    }
    ReleaseSRWLockExclusive(&g_0000000141EF68F8);
    {
        LockedPtr_14064B280 tLocked;
        sub_000000014064A880(&tLocked)->pObject->Vf12();
    }
    _InterlockedExchange8(&g_0000000141E28F19, 0);
    return true;
}
