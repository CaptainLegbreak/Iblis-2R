// Appends the job to one of the queue's lists under its spin lock, takes a reference on it and wakes a waiting thread.
extern "C" void _mm_pause(void);
extern "C" void* _InterlockedExchangePointer(void* volatile* pTarget, void* pValue);
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedExchangePointer, _InterlockedExchangeAdd16)

struct _RTL_CONDITION_VARIABLE;
extern "C" __declspec(dllimport) void __stdcall WakeConditionVariable(_RTL_CONDITION_VARIABLE* pCondition);

struct ListHead_140750BF0
{
    ListHead_140750BF0* pNext;              // 0x00
    ListHead_140750BF0* pPrev;              // 0x08
};
struct Queue_140750BF0
{
    char unk0x00[0x10];
    void* pLock;                            // 0x10: holds its own address while taken
    ListHead_140750BF0 aLists[3];           // 0x18
};
struct Job_140750900
{
    char aUnknown00[0x28];
    short nRefs;                            // 0x28
    ListHead_140750BF0 tLink;               // 0x30
};

// 0x0000000140750900
void sub_0000000140750900(Queue_140750BF0* pQueue, Job_140750900* pJob, int nList)
{
    void* volatile* pLock = &pQueue->pLock;
    while (_InterlockedExchangePointer(pLock, (void*)pLock))
    {
        do
        {
            _mm_pause();
        }
        while (*pLock);
    }

    ListHead_140750BF0* pLink = &pJob->tLink;
    ListHead_140750BF0* pList = &pQueue->aLists[nList];
    pLink->pPrev = pList->pPrev;
    pLink->pNext = pList;
    pList->pPrev = pLink;
    pLink->pPrev->pNext = pLink;
    _InterlockedExchangeAdd16(&pJob->nRefs, 1);
    pQueue->pLock = nullptr;
    WakeConditionVariable((_RTL_CONDITION_VARIABLE*)pQueue);
}
