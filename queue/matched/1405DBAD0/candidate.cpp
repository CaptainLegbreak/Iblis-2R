
#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct RefCount_1405DBAD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();      // 0x10
    virtual void DeleteThis();   // 0x18
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Service_1405DBAD0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
};

// A shared pointer held under an exclusive lock.
struct LockedPtr_1405DBAD0
{
    Service_1405DBAD0* pObject;     // 0x00
    RefCount_1405DBAD0* pRep;       // 0x08
    _RTL_SRWLOCK* pLock;            // 0x10
    bool bOwnsLock;                 // 0x18

    ~LockedPtr_1405DBAD0()
    {
        if (bOwnsLock)
            ReleaseSRWLockExclusive(pLock);
        RefCount_1405DBAD0* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pCount->DeleteThis();
            }
        }
    }
};

LockedPtr_1405DBAD0* sub_00000001405DAED0(LockedPtr_1405DBAD0* pResult);   // 0x00000001405DAED0
extern volatile char g_sub_00000001405DB570_Flag;   // 0x0000000141D39C98

// Once the pending flag is cleared (atomically), calls the locked service's slot 0x50.
// 0x00000001405DBAD0
void sub_00000001405DBAD0()
{
    if (_InterlockedExchange8(&g_sub_00000001405DB570_Flag, 0))
    {
        LockedPtr_1405DBAD0 tLocked;
        sub_00000001405DAED0(&tLocked)->pObject->Slot50();
    }
}
