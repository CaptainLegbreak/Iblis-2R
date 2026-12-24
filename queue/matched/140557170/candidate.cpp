// iblis: std:c++17
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedCompareExchange)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Shared_140557170
{
    char pad0[0xC4];
    volatile long nRefs;                    // 0xC4
};

struct SharedRef_140557170
{
    Shared_140557170* p;
    SharedRef_140557170(const SharedRef_140557170& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
};

struct Control_140557170
{
    void* pVtbl;
    volatile long nStrong;                  // 0x08
};

inline bool IncrementIfNonZero_140557170(Control_140557170* pRep)
{
    long nCount = pRep->nStrong;
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nStrong, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

// A pointer plus its control block: copying takes a strong reference if the object is still alive, else copies null.
struct WeakRef_140557170
{
    void* pObject;
    Control_140557170* pControl;

    WeakRef_140557170(const WeakRef_140557170& tOther) : pObject(tOther.pObject), pControl(tOther.pControl)
    {
        if (pControl && !IncrementIfNonZero_140557170(pControl))
            pObject = nullptr;
    }
};

template <class T>
inline T* CopyRange_140557170(const T* pFirst, const T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) T(*pFirst);
    return pDest;
}

// A vector with room for 8 elements inline; the capacity word's top bit marks storage it does not own.
struct SmallVector_140557170
{
    WeakRef_140557170* pData;               // 0x00
    size_t nSize;                           // 0x08
    size_t nCapacityWord;                   // 0x10
    char aInline[8 * sizeof(WeakRef_140557170)]; // 0x18

    const WeakRef_140557170* begin() const { return pData; }
    const WeakRef_140557170* end() const { return pData + nSize; }
    void Assign(const WeakRef_140557170* pFirst, const WeakRef_140557170* pLast)
    {
        const size_t n = pLast - pFirst;
        if (n)
        {
            if (n > 8)
            {
                pData = (WeakRef_140557170*)sub_0000000140B3AC60()->Allocate(n * sizeof(WeakRef_140557170), 0x10);
                nCapacityWord = n & 0x7FFFFFFFFFFFFFFFull;
            }
            CopyRange_140557170(pFirst, pLast, pData);
            nSize = n;
        }
    }

    SmallVector_140557170(const SmallVector_140557170& tOther)
    {
        nCapacityWord = 0x8000000000000008ull;
        nSize = 0;
        pData = (WeakRef_140557170*)aInline;
        Assign(tOther.pData, tOther.pData + tOther.nSize);
    }
};

struct Record_140557170
{
    int nType;                              // 0x00
    SharedRef_140557170 tShared;            // 0x08
    struct Data { char a[0x10]; } tData;    // 0x10
    WeakRef_140557170 tRef;                 // 0x20
    void* p30;                              // 0x30
    SmallVector_140557170 tList;            // 0x38

    Record_140557170(const Record_140557170& tOther);
};

// Copy constructor: adds a reference to the shared object, copies the weak references (null where expired) and the
// list.
// 0x0000000140557170
Record_140557170::Record_140557170(const Record_140557170& tOther)
    : nType(tOther.nType), tShared(tOther.tShared), tData(tOther.tData), tRef(tOther.tRef), p30(tOther.p30),
      tList(tOther.tList)
{
}
