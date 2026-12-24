#include <intrin.h>

typedef struct _RTL_SRWLOCK { void* Ptr; } SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK* pLock);

// A shared object's reference counts.
struct RefCount_1405DFBB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct Entry_1405DFBB0
{
    void* pObject;                          // 0x00
    RefCount_1405DFBB0* pRep;               // 0x08
};

struct Vector_141527AB0
{
    Entry_1405DFBB0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
};
extern Vector_141527AB0 g_0000000141D39D20;   // 0x0000000141D39D20
extern SRWLOCK g_0000000141E07690;   // 0x0000000141E07690
extern volatile char g_0000000141D39C99;   // 0x0000000141D39C99

struct Result_1405DFBB0
{
    void* p00;
    void* p08;
    __forceinline Result_1405DFBB0() : p00(nullptr), p08(nullptr) {}
};

struct Service_1405DFBB0
{
    virtual void Vf00(); virtual void Vf01(); virtual void Vf02(); virtual void Vf03();
    virtual void Vf04(); virtual void Vf05(); virtual void Vf06(); virtual void Vf07();
    virtual void Vf08(); virtual void Vf09(); virtual void Vf10(); virtual void Vf11();
    virtual void Vf12();   // 0x60
};

// A shared pointer to the service held together with its lock.
struct LockedPtr_1405DBAD0
{
    Service_1405DFBB0* pObject;             // 0x00
    RefCount_1405DFBB0* pRep;               // 0x08
    SRWLOCK* pLock;                         // 0x10
    bool bOwns;                             // 0x18

    __forceinline ~LockedPtr_1405DBAD0()
    {
        if (bOwns)
            ReleaseSRWLockExclusive(pLock);
        if (RefCount_1405DFBB0* p = pRep)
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

void sub_00000001405DCDB0();   // 0x00000001405DCDB0
void sub_00000001405DD000();   // 0x00000001405DD000
void sub_00000001405DC030(void* pObject, Result_1405DFBB0* pResult);   // 0x00000001405DC030
LockedPtr_1405DBAD0* sub_00000001405DAED0(LockedPtr_1405DBAD0* pResult);   // 0x00000001405DAED0

// Runs one update unless one is already running: two prepare steps, a pass over every
// registered entry under the lock, then slot 12 of the locked service.
// 0x00000001405DFBB0
bool sub_00000001405DFBB0()
{
    if (_InterlockedExchange8(&g_0000000141D39C99, 1))
        return false;
    sub_00000001405DCDB0();
    sub_00000001405DD000();
    AcquireSRWLockExclusive(&g_0000000141E07690);
    Entry_1405DFBB0* pEnd = g_0000000141D39D20.pData + g_0000000141D39D20.nSize;
    for (Entry_1405DFBB0* p = g_0000000141D39D20.pData; p != pEnd; ++p)
    {
        Result_1405DFBB0 tResult;
        sub_00000001405DC030(p->pObject, &tResult);
    }
    ReleaseSRWLockExclusive(&g_0000000141E07690);
    {
        LockedPtr_1405DBAD0 tLocked;
        sub_00000001405DAED0(&tLocked)->pObject->Vf12();
    }
    _InterlockedExchange8(&g_0000000141D39C99, 0);
    return true;
}
