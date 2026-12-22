// iblis: std:c++17
// Queues a call of the code at 0x1411011E0 with a copy of the text for the target at +0x08: builds the job,
// appends it to the target's queue under the queue's lock and wakes one waiting worker.
[[nodiscard]] inline void* __cdecl operator new(unsigned long long, void* pWhere) { return pWhere; }
struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void WakeConditionVariable(_RTL_CONDITION_VARIABLE* pVariable);

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Text_141101EF0
{
    const char* pData;                      // 0x00
    unsigned long long nLength;             // 0x08
};
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_140035890(const Text_141101EF0& tText) { sub_000000014005CDA0(this, tText.pData, tText.nLength); }
    String_140035890(const String_140035890& tOther);
    ~String_140035890();
};

struct Target_141101EF0;
void sub_0000000141101210(Target_141101EF0* pTarget);   // 0x0000000141101210
struct Job_141101EF0
{
    void (*pfnRun)(Target_141101EF0*);      // 0x00
    String_140035890 tText;                 // 0x08
    Target_141101EF0* pTarget;              // 0x30

    Job_141101EF0(void (*pfn)(Target_141101EF0*), const Text_141101EF0& tNew, Target_141101EF0* const& pNew)
        : pfnRun(pfn), tText(tNew), pTarget(pNew)
    {
    }
    Job_141101EF0(const Job_141101EF0& tOther);
};
struct Held_141101EF0
{
    virtual void Destroy(unsigned int nFlags);
};
// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Function_141101EF0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    Held_141101EF0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (Held_141101EF0*)(nValue & ~1ull) : (Held_141101EF0*)this;
    }
    Function_141101EF0(const Function_141101EF0& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    Function_141101EF0(Job_141101EF0 tJob);   // 0x0000000141101C60
    ~Function_141101EF0()
    {
        Held_141101EF0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0
struct Queue_141101EF0
{
    void* pUnknown00;                       // 0x00
    unsigned char tJobs[0x20];              // 0x08
    _RTL_SRWLOCK tLock;                     // 0x28
    _RTL_CONDITION_VARIABLE tWake;          // 0x30
};
struct Target_141101EF0
{
    void* pUnknown00;                       // 0x00
    Queue_141101EF0* pQueue;                // 0x08
};
struct Listener_141101EF0
{
    void* pVtbl;                            // 0x00
    Target_141101EF0* pTarget;              // 0x08
};

// 0x0000000141101EF0
void sub_0000000141101EF0(Listener_141101EF0* pListener, void* pUnused, const Text_141101EF0* pText)
{
    Target_141101EF0* pTarget = pListener->pTarget;
    Function_141101EF0 tJob(Job_141101EF0(sub_0000000141101210, *pText, pListener->pTarget));
    Queue_141101EF0* pQueue = pTarget->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    void* pSlot = sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs);
    *(unsigned long long*)pSlot = 1;
    sub_000000014008F8C0((unsigned long long*)pSlot, &tJob.nValue);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
