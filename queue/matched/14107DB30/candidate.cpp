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
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Text_14107DB30
{
    const char* pData;                      // 0x00
    unsigned long long nLength;             // 0x08
};
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1400357E0(const Text_14107DB30& tText) { sub_000000014005CDB0(this, tText.pData, tText.nLength); }
    String_1400357E0(const String_1400357E0& tOther);
    ~String_1400357E0();
};

struct Target_14107DB30;
void sub_000000014107CE40(Target_14107DB30* pTarget);   // 0x000000014107CE40
struct Job_14107DB30
{
    void (*pfnRun)(Target_14107DB30*);      // 0x00
    String_1400357E0 tText;                 // 0x08
    Target_14107DB30* pTarget;              // 0x30

    Job_14107DB30(void (*pfn)(Target_14107DB30*), const Text_14107DB30& tNew, Target_14107DB30* const& pNew)
        : pfnRun(pfn), tText(tNew), pTarget(pNew)
    {
    }
    Job_14107DB30(const Job_14107DB30& tOther);
};
struct Held_14107DB30
{
    virtual void Destroy(unsigned int nFlags);
};
// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Function_14107DB30
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    Held_14107DB30* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (Held_14107DB30*)(nValue & ~1ull) : (Held_14107DB30*)this;
    }
    Function_14107DB30(const Function_14107DB30& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    Function_14107DB30(Job_14107DB30 tJob);   // 0x000000014107D8A0
    ~Function_14107DB30()
    {
        Held_14107DB30* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0
struct Queue_14107DB30
{
    void* pUnknown00;                       // 0x00
    unsigned char tJobs[0x20];              // 0x08
    _RTL_SRWLOCK tLock;                     // 0x28
    _RTL_CONDITION_VARIABLE tWake;          // 0x30
};
struct Target_14107DB30
{
    void* pUnknown00;                       // 0x00
    Queue_14107DB30* pQueue;                // 0x08
};
struct Listener_14107DB30
{
    void* pVtbl;                            // 0x00
    Target_14107DB30* pTarget;              // 0x08
};

// 0x000000014107DB30
void sub_000000014107DB30(Listener_14107DB30* pListener, void* pUnused, const Text_14107DB30* pText)
{
    Target_14107DB30* pTarget = pListener->pTarget;
    Function_14107DB30 tJob(Job_14107DB30(sub_000000014107CE40, *pText, pListener->pTarget));
    Queue_14107DB30* pQueue = pTarget->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    void* pSlot = sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs);
    *(unsigned long long*)pSlot = 1;
    sub_000000014007FF80((unsigned long long*)pSlot, &tJob.nValue);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
