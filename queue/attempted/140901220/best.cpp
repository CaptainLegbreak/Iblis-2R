#include <new>
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct Allocator_140901220
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};

struct Interface_141D0B640
{
    char pad00[0x10];
    Allocator_140901220* pAllocator;        // 0x10
};
extern Interface_141D0B640* g_0000000141D0B640;     // 0x0000000141D0B640

// A type-erased callable kept in place: slot 0 destroys it, slot 2 moves it into another buffer.
struct Callable_140901220
{
    virtual void Destroy(bool bFree);
    virtual void Slot1();
    virtual void MoveTo(Callable_140901220* pDest);
    void* pData;                            // 0x08
};

struct OptionalCallable_140901220
{
    void* aStorage[2];                      // 0x00

    Callable_140901220& Value() { return *reinterpret_cast<Callable_140901220*>(aStorage); }
    bool bEngaged = false;                  // 0x10

    void Reset()
    {
        if (bEngaged)
            Value().Destroy(false);
        bEngaged = false;
    }

    OptionalCallable_140901220& operator=(OptionalCallable_140901220&& tOther)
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

struct Link_140901220
{
    Link_140901220* pNext = this;           // 0x00
    Link_140901220* pPrev = this;           // 0x08

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
    }

    void InsertBefore(Link_140901220* pWhere)
    {
        Unlink();
        pPrev = pWhere->pPrev;
        pNext = pWhere;
        pWhere->pPrev = this;
        pPrev->pNext = this;
    }
};

struct Task_140901220 : Link_140901220
{
    void* pContext;                         // 0x10
    OptionalCallable_140901220 tCallback;   // 0x18
};

struct Queue_140901220
{
    char pad00[0x1038];
    char tLock[0x8];                        // 0x1038
    Link_140901220 aLists[0x7];             // 0x1040
    char pad10B0[0x8];
    unsigned int nCurrent;                  // 0x10B8
};

// Queues the callback (moved in) with its context on the current list, under the queue's lock.
// 0x0000000140901220
void sub_0000000140901220(Queue_140901220* pQueue, void* pContext, OptionalCallable_140901220* pCallback)
{
    void* pMemory = g_0000000141D0B640->pAllocator->Allocate(sizeof(Task_140901220), 8);
    Task_140901220* pTask = ::new (pMemory) Task_140901220();
    pTask->pContext = pContext;
    pTask->tCallback = static_cast<OptionalCallable_140901220&&>(*pCallback);
    AcquireSRWLockExclusive(pQueue->tLock);
    pTask->Unlink();
    Link_140901220* pHead = &pQueue->aLists[pQueue->nCurrent];
    pTask->pPrev = pHead->pPrev;
    pTask->pNext = pHead;
    pHead->pPrev = pTask;
    pTask->pPrev->pNext = pTask;
    ReleaseSRWLockExclusive(pQueue->tLock);
}
