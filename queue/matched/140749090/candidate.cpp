#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_1405E8800
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1405E8800()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// An optional value: destroyed if present, then marked empty.
template <class T>
struct Optional_1405E8800
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_1405E8800()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// Inline storage that needs no destruction.
template <int N>
struct Inline_1405E8800
{
    char aData[N];
};

// A buffer and what follows it.
struct Entry_1405E8800
{
    Buffer_1405E8800 tBuffer;   // 0x00
    char aPad18[0x38];
};

struct Members_1405E8800
{
    char aPad00[0x10];
    Buffer_1405E8800 tFirst;                                      // 0x010
    char aPad28[0x40];
    Buffer_1405E8800 tSecond;                                     // 0x068
    Optional_1405E8800<Inline_1405E8800<0x108> > tOptional80;     // 0x080
    Buffer_1405E8800 tThird;                                      // 0x190
    char aPad1A8[0x40];
    Optional_1405E8800<Entry_1405E8800> tOptional1E8;             // 0x1E8
    Optional_1405E8800<Inline_1405E8800<0x10> > tOptional240;     // 0x240
};

struct Record_1407493B0
{
    Record_1407493B0& Assign(Record_1407493B0& tOther);   // 0x00000001407493B0
};
struct Object_1405E8800;
void sub_00000001405E8800(Object_1405E8800* pThis);   // 0x00000001405E8800
struct Record_1407492D0
{
    char aBytes[0x258];

    Record_1407492D0(Record_1407492D0&& tOther);   // 0x00000001407492D0
    ~Record_1407492D0() { sub_00000001405E8800(reinterpret_cast<Object_1405E8800*>(this)); }
    Record_1407492D0& operator=(Record_1407492D0&& tOther)
    {
        reinterpret_cast<Record_1407493B0*>(this)->Assign(reinterpret_cast<Record_1407493B0&>(tOther));
        return *this;
    }
};
// The record whose destructor the original has inline in the second loop and calls in the first.
struct Held
{
    union { Record_1407492D0 tRecord; };

    Held(Record_1407492D0&& tOther) { new (&tRecord) Record_1407492D0(static_cast<Record_1407492D0&&>(tOther)); }
    ~Held() { reinterpret_cast<Members_1405E8800&>(tRecord).~Members_1405E8800(); }
};
struct Less
{
    char cUnused;                           // 0x00, passed along and never read

    Less(char c) : cUnused(c) {}
};
void sub_0000000140749860(Record_1407492D0* pFirst, long long nHole, long long nCount, Record_1407492D0&& tValue, Less tLess);   // 0x0000000140749860
// iblis: differs the same function under this sort's names for its entry and its comparison
template<class T, class L> __forceinline void MakeHeap(T* pFirst, T* pLast, L tLess)
{
    const long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        long long nHole = (nCount >> 1) - 1;
        for (;;)
        {
            T tValue(static_cast<T&&>(pFirst[nHole]));
            sub_0000000140749860(pFirst, nHole, nCount, static_cast<T&&>(tValue), tLess);
            if (nHole == 0)
                break;
            --nHole;
        }
    }
}
template<class T, class L> __forceinline void SortHeap(T* pFirst, T* pLast, L tLess)
{
    while (pLast - pFirst > 1)
    {
        --pLast;
        Held tHeld(static_cast<T&&>(*pLast));
        *pLast = static_cast<T&&>(*pFirst);
        sub_0000000140749860(pFirst, 0, pLast - pFirst, static_cast<T&&>(tHeld.tRecord), tLess);
    }
}

// Sorts with a heap: the whole range is made one, then its largest entry goes to the end each time.
// 0x0000000140749090
void sub_0000000140749090(Record_1407492D0* pFirst, Record_1407492D0* pLast, Less tLess)
{
    MakeHeap(pFirst, pLast, tLess);
    SortHeap(pFirst, pLast, tLess);
}
