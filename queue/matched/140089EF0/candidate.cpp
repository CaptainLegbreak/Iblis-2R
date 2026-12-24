struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct CallableBase_140089EF0
{
    virtual void Destroy(int nFlags);
};

// A type-erased callable: bit 0 set means a heap pointer (1 alone is empty); clear means the object lives in place.
struct Callable_140089EF0
{
    Tagged14005F1C0 tTag;                   // 0x00
    void* apRest[4];

    CallableBase_140089EF0* Get()
    {
        return tTag.bHeap ? (CallableBase_140089EF0*)(tTag.nValue & ~1ull) : (CallableBase_140089EF0*)this;
    }
    void Reset()
    {
        CallableBase_140089EF0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70(&tTag);
        }
    }
};

struct Deque_140089EF0;
struct Iterator_140089EF0
{
    Deque_140089EF0* pDeque;                // 0x00
    unsigned long long nOffset;             // 0x08

    Callable_140089EF0& operator*() const;
    Iterator_140089EF0 operator++() { ++nOffset; return *this; }
    Iterator_140089EF0 operator++(int) { Iterator_140089EF0 t = *this; ++nOffset; return t; }
    bool operator!=(Iterator_140089EF0 o) const { return nOffset != o.nOffset; }
};

struct Deque_140089EF0
{
    Callable_140089EF0** ppMap;             // 0x00
    unsigned long long nMapSize;            // 0x08
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18


};

inline Callable_140089EF0& Iterator_140089EF0::operator*() const
{
    unsigned long long i = nOffset;
    const unsigned long long nBlock = (i >> 3) & (pDeque->nMapSize - 1);
    i &= 7;
    return pDeque->ppMap[nBlock][i];
}

// Destroys the callables in a block deque (8 per block), then frees every block and the block map.
// 0x0000000140089EF0
void sub_0000000140089EF0(void* pObject)
{
    Deque_140089EF0* pDeque = (Deque_140089EF0*)pObject;
    Iterator_140089EF0 it = { pDeque, pDeque->nOffset }, itEnd = { pDeque, pDeque->nOffset + pDeque->nSize };
    if (it != itEnd)
    {
        Iterator_140089EF0 itCurrent = it;
        do
        {
            (*itCurrent).Reset();
            itCurrent = ++it;
        } while (it != itEnd);
    }
    for (unsigned long long i = 0; i < pDeque->nMapSize; ++i)
    {
        void* pBlock = pDeque->ppMap[i];
        sub_0000000140B3AC60()->Free(pBlock);
    }
    void* pMap = pDeque->ppMap;
    sub_0000000140B3AC60()->Free(pMap);
}
