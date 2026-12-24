#include <new>
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct Allocator_14088FC80
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};

struct Interface_141C1C470
{
    char pad00[0x10];
    Allocator_14088FC80* pAllocator;        // 0x10
};
extern Interface_141C1C470* g_0000000141C1C470;     // 0x0000000141C1C470

// A type-erased callable kept in place: slot 0 destroys it, slot 2 moves it into another buffer.
struct Callable_14088FC80
{
    virtual void Destroy(bool bFree);
    virtual void Slot1();
    virtual void MoveTo(Callable_14088FC80* pDest);
    void* pData;                            // 0x08
};

struct OptionalCallable_14088FC80
{
    void* aStorage[2];                      // 0x00

    Callable_14088FC80& Value() { return *reinterpret_cast<Callable_14088FC80*>(aStorage); }
    bool bEngaged = false;                  // 0x10

    void Reset()
    {
        if (bEngaged)
            Value().Destroy(false);
        bEngaged = false;
    }

    OptionalCallable_14088FC80& operator=(OptionalCallable_14088FC80&& tOther)
    {
        if (&tOther != this)
        {
            Reset();
            if (tOther.bEngaged)
            {
                tOther.Value().MoveTo(&Value());
                tOther.Reset();
                bEngaged = true;
            }
        }
        return *this;
    }
};

struct Link_14088FC80
{
    Link_14088FC80* pNext = this;           // 0x00
    Link_14088FC80* pPrev = this;           // 0x08

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
    }

    void InsertBefore(Link_14088FC80* pWhere)
    {
        Unlink();
        pPrev = pWhere->pPrev;
        pNext = pWhere;
        pWhere->pPrev = this;
        pPrev->pNext = this;
    }
};

struct Task_14088FC80 : Link_14088FC80
{
    void* pContext;                         // 0x10
    OptionalCallable_14088FC80 tCallback;   // 0x18
};

struct Queue_14088FC80
{
    char pad00[0x1038];
    char tLock[0x8];                        // 0x1038
    Link_14088FC80 aLists[0x7];             // 0x1040
    char pad10B0[0x8];
    unsigned int nCurrent;                  // 0x10B8
};

// Queues the callback (moved in) with its context on the current list, under the queue's lock.
// 0x000000014088FC80
void sub_000000014088FC80(Queue_14088FC80* pQueue, void* pContext, OptionalCallable_14088FC80* pCallback)
{
    void* pMemory = g_0000000141C1C470->pAllocator->Allocate(sizeof(Task_14088FC80), 8);
    Task_14088FC80* pTask = ::new (pMemory) Task_14088FC80();
    pTask->pContext = pContext;
    pTask->tCallback = static_cast<OptionalCallable_14088FC80&&>(*pCallback);
    AcquireSRWLockExclusive(pQueue->tLock);
    pTask->Unlink();
    Link_14088FC80* pHead = &pQueue->aLists[pQueue->nCurrent];
    pTask->pPrev = pHead->pPrev;
    pTask->pNext = pHead;
    pHead->pPrev = pTask;
    pTask->pPrev->pNext = pTask;
    ReleaseSRWLockExclusive(pQueue->tLock);
}
