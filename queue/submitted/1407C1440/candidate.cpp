extern "C" void _mm_pause(void);
extern "C" void* _InterlockedExchangePointer(void* volatile* pTarget, void* pValue);
#pragma intrinsic(_InterlockedExchangePointer)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);

struct ListHead_1407C1440
{
    ListHead_1407C1440* pNext;              // 0x00
    ListHead_1407C1440* pPrev;              // 0x08
};

struct Queue_1407C1440
{
    char unk0x00[0x10];
    void* volatile pLock;                   // 0x10: holds its own address while taken
    ListHead_1407C1440 aLists[3];           // 0x18
};

struct Owner_1407C1440
{
    char unk0x00[0x1A0];
    Queue_1407C1440* pQueue;                // 0x1A0
};

bool sub_00000001407C1620(ListHead_1407C1440* pList, Queue_1407C1440* pQueue, void* pArg3, char nArg4);   // 0x00000001407C1620

inline ListHead_1407C1440* FindBusyList_1407C1440(Queue_1407C1440* pQueue)
{
    for (long long nIndex = 2; nIndex >= 0; --nIndex)
    {
        ListHead_1407C1440* pList = &pQueue->aLists[nIndex];
        if (pList->pNext != pList)
        {
            return pList;
        }
    }
    return nullptr;
}

// Waits until all three lists of the owner's queue are empty, running the first busy list's work (or yielding) while any is not.
// 0x00000001407C1440
void sub_00000001407C1440(Owner_1407C1440* pOwner)
{
    for (;;)
    {
        Queue_1407C1440* pQueue = pOwner->pQueue;
        void* volatile* pLock = &pQueue->pLock;
        while (_InterlockedExchangePointer(pLock, (void*)pLock))
        {
            do
            {
                _mm_pause();
            }
            while (*pLock);
        }

        ListHead_1407C1440* pList = FindBusyList_1407C1440(pQueue);
        if (!pList)
        {
            *pLock = nullptr;
            return;
        }

        *pLock = nullptr;
        if (!sub_00000001407C1620(pList, pOwner->pQueue, nullptr, (char)0xFF))
        {
            Sleep(0);
        }
    }
}
