struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct CallableBase_14009A5F0
{
    virtual void Destroy(int nFlags);
};

// A type-erased callable: bit 0 set means a heap pointer (1 alone is empty); clear means the object lives in place.
struct Callable_14009A5F0
{
    Tagged14005F1C0 tTag;                   // 0x00
    void* apRest[4];

    CallableBase_14009A5F0* Get()
    {
        return tTag.bHeap ? (CallableBase_14009A5F0*)(tTag.nValue & ~1ull) : (CallableBase_14009A5F0*)this;
    }
    void Reset()
    {
        CallableBase_14009A5F0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(&tTag);
        }
    }
};

struct Deque_14009A5F0;
struct Iterator_14009A5F0
{
    Deque_14009A5F0* pDeque;                // 0x00
    unsigned long long nOffset;             // 0x08

    Callable_14009A5F0& operator*() const;
    Iterator_14009A5F0 operator++() { ++nOffset; return *this; }
    Iterator_14009A5F0 operator++(int) { Iterator_14009A5F0 t = *this; ++nOffset; return t; }
    bool operator!=(Iterator_14009A5F0 o) const { return nOffset != o.nOffset; }
};

struct Deque_14009A5F0
{
    Callable_14009A5F0** ppMap;             // 0x00
    unsigned long long nMapSize;            // 0x08
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18


};

inline Callable_14009A5F0& Iterator_14009A5F0::operator*() const
{
    unsigned long long i = nOffset;
    const unsigned long long nBlock = (i >> 3) & (pDeque->nMapSize - 1);
    i &= 7;
    return pDeque->ppMap[nBlock][i];
}

// Destroys the callables in a block deque (8 per block), then frees every block and the block map.
// 0x000000014009A5F0
void sub_000000014009A5F0(void* pObject)
{
    Deque_14009A5F0* pDeque = (Deque_14009A5F0*)pObject;
    Iterator_14009A5F0 it = { pDeque, pDeque->nOffset }, itEnd = { pDeque, pDeque->nOffset + pDeque->nSize };
    if (it != itEnd)
    {
        Iterator_14009A5F0 itCurrent = it;
        do
        {
            (*itCurrent).Reset();
            itCurrent = ++it;
        } while (it != itEnd);
    }
    for (unsigned long long i = 0; i < pDeque->nMapSize; ++i)
    {
        void* pBlock = pDeque->ppMap[i];
        sub_0000000140BB4BD0()->Free(pBlock);
    }
    void* pMap = pDeque->ppMap;
    sub_0000000140BB4BD0()->Free(pMap);
}
