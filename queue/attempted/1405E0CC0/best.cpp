// Sets a sound group's volume by name: finds the group, clamps the volume to 0..1, keeps it and passes it, scaled by
// the group's factor, to the locked sound service for the group's channel. Returns the service's answer, or false when
// no group has that name.
#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

extern "C" int memcmp(const void* a, const void* b, unsigned long long n);
#pragma intrinsic(memcmp)

struct RefCount_1405DBAD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();      // 0x10
    virtual void DeleteThis();   // 0x18
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Service_1405E0CC0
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
    virtual bool SetVolume(int nChannel, float fVolume);   // 0x80
};

// A shared pointer held under an exclusive lock.
struct LockedPtr_1405DBAD0
{
    Service_1405E0CC0* pObject;     // 0x00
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

struct Name_1405E0CC0
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

struct Group_1405E0CC0
{
    Name_1405E0CC0 tName;           // 0x00
    char pad10[0x88 - 0x10];
    int nChannel;                   // 0x88
    char pad8C[4];
    float fScale;                   // 0x90
    float fVolume;                  // 0x94
};

extern Group_1405E0CC0* g_0000000141997420;   // 0x0000000141997420  elements
extern long long g_0000000141997428;          // 0x0000000141997428  element count

__forceinline bool Equal_1405E0CC0(const Name_1405E0CC0& a, const Name_1405E0CC0& b)
{
    unsigned long long n = b.nLength < a.nLength ? b.nLength : a.nLength;
    if (n != 0 && memcmp(a.pText, b.pText, n) != 0)
        return false;
    return (int)a.nLength == (int)b.nLength;
}

template <class T>
__forceinline const T& Clamp_1405E0CC0(const T& v, const T& lo, const T& hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

// 0x00000001405E0CC0
bool sub_00000001405E0CC0(const Name_1405E0CC0& tName, float fVolume)
{
    Group_1405E0CC0* pGroup = g_0000000141997420;
    Group_1405E0CC0* pEnd = g_0000000141997420 + g_0000000141997428;
    if (pGroup != pEnd)
    {
        Name_1405E0CC0 tKey = tName;
        for (; pGroup != pEnd; ++pGroup)
        {
            if (Equal_1405E0CC0(pGroup->tName, tKey))
                break;
        }
    }
    if (pGroup == pEnd)
        return false;

    float fClamped = Clamp_1405E0CC0(fVolume, 0.0f, 1.0f);
    pGroup->fVolume = fClamped;
    LockedPtr_1405DBAD0 tLocked;
    return sub_00000001405DAED0(&tLocked)->pObject->SetVolume(pGroup->nChannel, fClamped * pGroup->fScale);
}
