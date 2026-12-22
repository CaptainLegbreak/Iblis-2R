#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct RefCount_14064F1D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();      // 0x10
    virtual void DeleteThis();   // 0x18
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Service_14064F1D0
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
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8(void* pHandle);
};

// A shared pointer held under an exclusive lock.
struct SharedPtr_14064F1D0
{
    void* pObject;                  // 0x00
    RefCount_14064F1D0* pRep;       // 0x08

    __forceinline void Release(RefCount_14064F1D0* pCount)
    {
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                    pCount->DeleteThis();
            }
        }
    }
    __forceinline void Reset()
    {
        RefCount_14064F1D0* pCount = pRep;
        pObject = nullptr;
        pRep = nullptr;
        Release(pCount);
    }
    ~SharedPtr_14064F1D0()
    {
        RefCount_14064F1D0* pCount = pRep;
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
struct LockedPtr_14064B280
{
    Service_14064F1D0* pObject;     // 0x00
    RefCount_14064F1D0* pRep;       // 0x08
    _RTL_SRWLOCK* pLock;            // 0x10
    bool bOwnsLock;                 // 0x18

    ~LockedPtr_14064B280()
    {
        if (bOwnsLock)
            ReleaseSRWLockExclusive(pLock);
        RefCount_14064F1D0* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                    pCount->DeleteThis();
            }
        }
    }
};

LockedPtr_14064B280* sub_000000014064A880(LockedPtr_14064B280* pResult);   // 0x000000014064A880
struct Handle_14064F1D0
{
    char unk0x00[0x20];
    SharedPtr_14064F1D0 tItem;      // 0x20
    char unk0x30[0x6C - 0x30];
    bool bActive;                   // 0x6C

    ~Handle_14064F1D0();
};

// Destructor: hands the held item back to the locked service (its slot 0x1A8), lets go of it and clears the flag.
// 0x000000014064F1D0
Handle_14064F1D0::~Handle_14064F1D0()
{
    if (tItem.pObject)
    {
        {
            LockedPtr_14064B280 tLocked;
            sub_000000014064A880(&tLocked)->pObject->Slot1A8(&tItem);
        }
        tItem.Reset();
    }
    bActive = false;
    _ReadWriteBarrier();   // not original: keeps the store ahead of the member's destructor
}
