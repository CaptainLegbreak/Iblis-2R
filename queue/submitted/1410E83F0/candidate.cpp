struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct CallableBase_1410E83F0
{
    virtual void Destroy(int nFlags);
};

// A type-erased callable: bit 0 set means a heap pointer (1 alone is empty); clear means the object lives in place.
struct Callable_1410E83F0
{
    Tagged14005F1C0 tTag;                   // 0x00
    void* apRest[4];

    CallableBase_1410E83F0* Get()
    {
        return tTag.bHeap ? (CallableBase_1410E83F0*)(tTag.nValue & ~1ull) : (CallableBase_1410E83F0*)this;
    }
    void Reset()
    {
        CallableBase_1410E83F0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(&tTag);
        }
    }
};

struct Deque_1410E83F0;
struct Iterator_1410E83F0
{
    Deque_1410E83F0* pDeque;                // 0x00
    unsigned long long nOffset;             // 0x08

    Callable_1410E83F0& operator*() const;
    Iterator_1410E83F0 operator++() { ++nOffset; return *this; }
    Iterator_1410E83F0 operator++(int) { Iterator_1410E83F0 t = *this; ++nOffset; return t; }
    bool operator!=(Iterator_1410E83F0 o) const { return nOffset != o.nOffset; }
};

struct Deque_1410E83F0
{
    Callable_1410E83F0** ppMap;             // 0x00
    unsigned long long nMapSize;            // 0x08
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18

    void Clear()
    {
        Iterator_1410E83F0 it = { this, nOffset }, itEnd = { this, nOffset + nSize };
        if (it != itEnd)
        {
            Iterator_1410E83F0 cur = it;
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

inline Callable_1410E83F0& Iterator_1410E83F0::operator*() const
{
    unsigned long long i = nOffset;
    const unsigned long long nBlock = (i >> 3) & (pDeque->nMapSize - 1);
    i &= 7;
    return pDeque->ppMap[nBlock][i];
}

void sub_000000014009A5F0(void* pObject);   // 0x000000014009A5F0

struct Queue_1410E83F0
{
    Deque_1410E83F0 tItems;                 // 0x00
    _RTL_SRWLOCK tLock;                     // 0x20
    unsigned long long n28;                 // 0x28
};

// Empties the queue of callables under its lock and destroys it.
// 0x00000001410E83F0
void sub_00000001410E83F0(Queue_1410E83F0* pQueue)
{
    AcquireSRWLockExclusive(&pQueue->tLock);
    pQueue->tItems.Clear();
    ReleaseSRWLockExclusive(&pQueue->tLock);
    pQueue->n28 = 0;
    sub_000000014009A5F0(&pQueue->tItems);
}
