struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct CallableBase_141064120
{
    virtual void Destroy(int nFlags);
};

// A type-erased callable: bit 0 set means a heap pointer (1 alone is empty); clear means the object lives in place.
struct Callable_141064120
{
    Tagged14005F1C0 tTag;                   // 0x00
    void* apRest[4];

    CallableBase_141064120* Get()
    {
        return tTag.bHeap ? (CallableBase_141064120*)(tTag.nValue & ~1ull) : (CallableBase_141064120*)this;
    }
    void Reset()
    {
        CallableBase_141064120* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70(&tTag);
        }
    }
};

struct Deque_141064120;
struct Iterator_141064120
{
    Deque_141064120* pDeque;                // 0x00
    unsigned long long nOffset;             // 0x08

    Callable_141064120& operator*() const;
    Iterator_141064120 operator++() { ++nOffset; return *this; }
    Iterator_141064120 operator++(int) { Iterator_141064120 t = *this; ++nOffset; return t; }
    bool operator!=(Iterator_141064120 o) const { return nOffset != o.nOffset; }
};

struct Deque_141064120
{
    Callable_141064120** ppMap;             // 0x00
    unsigned long long nMapSize;            // 0x08
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18

    void Clear()
    {
        Iterator_141064120 it = { this, nOffset }, itEnd = { this, nOffset + nSize };
        if (it != itEnd)
        {
            Iterator_141064120 cur = it;
            do
            {
                (*cur).Reset();
                cur = ++it;
            } while (it != itEnd);
        }
        nOffset = 0;
        nSize = 0;
    }
};

inline Callable_141064120& Iterator_141064120::operator*() const
{
    unsigned long long i = nOffset;
    const unsigned long long nBlock = (i >> 3) & (pDeque->nMapSize - 1);
    i &= 7;
    return pDeque->ppMap[nBlock][i];
}

void sub_0000000140089EF0(void* pObject);   // 0x0000000140089EF0

struct Queue_141064120
{
    Deque_141064120 tItems;                 // 0x00
    _RTL_SRWLOCK tLock;                     // 0x20
    unsigned long long n28;                 // 0x28
};

// Empties the queue of callables under its lock and destroys it.
// 0x0000000141064120
void sub_0000000141064120(Queue_141064120* pQueue)
{
    AcquireSRWLockExclusive(&pQueue->tLock);
    pQueue->tItems.Clear();
    ReleaseSRWLockExclusive(&pQueue->tLock);
    pQueue->n28 = 0;
    sub_0000000140089EF0(&pQueue->tItems);
}
