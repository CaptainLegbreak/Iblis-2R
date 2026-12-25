extern "C" void _mm_pause(void);
extern "C" void* _InterlockedExchangePointer(void* volatile* pTarget, void* pValue);
#pragma intrinsic(_InterlockedExchangePointer)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);

struct ListHead_140750BF0
{
    ListHead_140750BF0* pNext;              // 0x00
    ListHead_140750BF0* pPrev;              // 0x08
};

struct Queue_140750BF0
{
    char unk0x00[0x10];
    void* volatile pLock;                   // 0x10: holds its own address while taken
    ListHead_140750BF0 aLists[3];           // 0x18
};

struct Owner_140750BF0
{
    char unk0x00[0x1A0];
    Queue_140750BF0* pQueue;                // 0x1A0
};

bool sub_0000000140750DD0(ListHead_140750BF0* pList, Queue_140750BF0* pQueue, void* pArg3, char nArg4);   // 0x0000000140750DD0

inline ListHead_140750BF0* FindBusyList_140750BF0(Queue_140750BF0* pQueue)
{
    for (long long nIndex = 2; nIndex >= 0; --nIndex)
    {
        ListHead_140750BF0* pList = &pQueue->aLists[nIndex];
        if (pList->pNext != pList)
        {
            return pList;
        }
    }
    return nullptr;
}

// Waits until all three lists of the owner's queue are empty, running the first busy list's work (or yielding) while any is not.
// 0x0000000140750BF0
void sub_0000000140750BF0(Owner_140750BF0* pOwner)
{
    for (;;)
    {
        Queue_140750BF0* pQueue = pOwner->pQueue;
        void* volatile* pLock = &pQueue->pLock;
        while (_InterlockedExchangePointer(pLock, (void*)pLock))
        {
            do
            {
                _mm_pause();
            }
            while (*pLock);
        }

        ListHead_140750BF0* pList = FindBusyList_140750BF0(pQueue);
        if (!pList)
        {
            *pLock = nullptr;
            return;
        }

        *pLock = nullptr;
        if (!sub_0000000140750DD0(pList, pOwner->pQueue, nullptr, (char)0xFF))
        {
            Sleep(0);
        }
    }
}
