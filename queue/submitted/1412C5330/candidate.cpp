// iblis: std:c++17
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_1412C5330
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412C5330
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTagged;         // 0x00
    };
    char aStorage[0x20];                    // 0x08

    Callback_1412C5330(const Callback_1412C5330& t)
    {
        nTagged = 1;
        sub_000000014006E5A0(reinterpret_cast<Storage_14006E5A0*>(this), reinterpret_cast<Storage_14006E5A0*>(const_cast<Callback_1412C5330*>(&t)));
    }
    Target_1412C5330* Get()
    {
        return bHeap ? reinterpret_cast<Target_1412C5330*>(nTagged & ~1ull) : reinterpret_cast<Target_1412C5330*>(this);
    }
    ~Callback_1412C5330()
    {
        if (Target_1412C5330* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
// What the timer calls at its end: the callback, with the timer's number and its list.
struct Lambda_1412C6830
{
    Callback_1412C5330 tDone;               // 0x00
    unsigned long long n28;                 // 0x28
    unsigned long long n30;                 // 0x30

    Lambda_1412C6830(const Callback_1412C5330& t, unsigned long long nId, void* pTimers) : tDone(t), n28(nId), n30(reinterpret_cast<unsigned long long>(pTimers)) {}
};
extern "C" long _InterlockedExchangeAdd(volatile long* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Counts_1412C5330
{
    virtual void* DeletingDestructor(unsigned int nFlags);
    virtual void* GetDeleter();
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
struct Shared_1412C6830
{
    void* pObject;                          // 0x00
    Counts_1412C5330* pCounts;              // 0x08

    ~Shared_1412C6830()
    {
        if (pCounts)
            pCounts->Release();
    }
};
struct Bound_1412C6830
{
    int n;                                  // 0x00
};
Shared_1412C6830 sub_00000001412C6830(void* pOwner, const int& nValue, const Bound_1412C6830& tStart, const Lambda_1412C6830& tDone, void* pLast);   // 0x00000001412C6830
struct SharedPtr_1400869B0
{
    void* pObject;                          // 0x00
    void* pCounts;                          // 0x08

    SharedPtr_1400869B0& operator=(SharedPtr_1400869B0&& tFrom);   // 0x00000001400869B0
    // iblis: differs the assignment as the class has it; verified as a function of two pointers
};
struct Value_1412C5FA0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};
struct Map_1412C5FA0
{
    void* aUnknown[5];

    Value_1412C5FA0* Get(const unsigned long long* pKey);   // 0x00000001412C5FA0
};
struct CRITICAL_SECTION
{
    void* aUnknown[5];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);   // 0x000000014154E860
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);   // 0x000000014154E858
struct Lock_1412C5330
{
    CRITICAL_SECTION& tSection;

    Lock_1412C5330(CRITICAL_SECTION& t) : tSection(t) { EnterCriticalSection(&t); }
    ~Lock_1412C5330() { LeaveCriticalSection(&tSection); }
};
struct Timers_1412C5330
{
    char unk0x00[0x78];
    void* tContext[2];                      // 0x78
    CRITICAL_SECTION tSection;              // 0x88
    unsigned long long nLastId;             // 0xB0
    char unk0xB8[0xE2 - 0xB8];
    bool bStopped;                          // 0xE2
    char unk0xE3[0x108 - 0xE3];
    Map_1412C5FA0 tTasks;                   // 0x108

    unsigned long long Add(void* pTask, int nDelay, const Callback_1412C5330& tDone);
};

// Makes a timer that calls tDone at its end, lists it under a new number and returns the number.
// 0x00000001412C5330
unsigned long long Timers_1412C5330::Add(void* pTask, int nDelay, const Callback_1412C5330& tDone)
{
    const int nStart = nDelay;
    Lock_1412C5330 tLock(tSection);
    const unsigned long long nId = ++nLastId;
    if (bStopped)
        return nId;
    *reinterpret_cast<SharedPtr_1400869B0*>(tTasks.Get(&nId)) = reinterpret_cast<SharedPtr_1400869B0&&>(static_cast<Shared_1412C6830&&>(sub_00000001412C6830(pTask, nDelay, Bound_1412C6830{ nStart }, Lambda_1412C6830(tDone, nId, this), &tContext)));
    return nId;
}
