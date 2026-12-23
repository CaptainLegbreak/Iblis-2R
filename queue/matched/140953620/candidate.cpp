// Stops the queue: clears its state and, unless it is already stopped, resets the pending count and the shared owner's handle, then flushes the list.
extern "C" long _InterlockedExchangeAdd(long* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;      // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags); // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140953620
{
    virtual void Destroy(int nFlags);
    long nRefs; // 0x08
    char pad0C[0x30 - 0x0C];
    void* pHandle; // 0x30
};

struct List_140953620;
struct Queue_140953620
{
    char pad00[0x10];
    char aList[0x08];          // 0x10
    Shared_140953620* pShared; // 0x18
    char pad20[0x38 - 0x20];
    unsigned long long nPending; // 0x38
    unsigned char bStopped;      // 0x40
};

struct Connection_1409538C0;
struct Connection_1409538C0
{
    void Disconnect();   // 0x00000001409538C0
};
struct Owner_00000001409535A0;
void sub_00000001409535A0(Owner_00000001409535A0* pQueue);   // 0x00000001409535A0
Connection_1409538C0* sub_0000000140953740(Connection_1409538C0* pList, void** ppItem);   // 0x0000000140953740
// iblis: differs the reference is passed by the address of a temporary, as the ABI does for a by-value class

// The parameters named u<n>_ are never read: they are inferred from the register choice alone.
// 0x0000000140953620
void sub_0000000140953620(Queue_140953620* pQueue, long long u1_)
{
    List_140953620* pList = reinterpret_cast<List_140953620*>(pQueue->aList);
    ((Connection_1409538C0*)pList)->Disconnect();
    sub_00000001409535A0((Owner_00000001409535A0*)pQueue);
    if (!pQueue->bStopped)
    {
        pQueue->nPending = 0;
        Shared_140953620*& pShared = *(Shared_140953620**)&u1_; pShared = pQueue->pShared;
        if (pShared)
            _InterlockedIncrement((long*)((char*)pShared + 8));
        pShared->pHandle = 0;
        if (_InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pShared, 0);
            else
                sub_00000001407E3030(pShared, 0);
        }
        void* pItem = 0;
        sub_0000000140953740((Connection_1409538C0*)pList, &pItem);
    }
}
