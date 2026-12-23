#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_140658140
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140658140()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// An optional value: destroyed if present, then marked empty.
template <class T>
struct Optional_140658140
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_140658140()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// Inline storage that needs no destruction.
template <int N>
struct Inline_140658140
{
    char aData[N];
};

// A buffer and what follows it.
struct Entry_140658140
{
    Buffer_140658140 tBuffer;   // 0x00
    char aPad18[0x38];
};

struct Members_140658140
{
    char aPad00[0x10];
    Buffer_140658140 tFirst;                                      // 0x010
    char aPad28[0x40];
    Buffer_140658140 tSecond;                                     // 0x068
    Optional_140658140<Inline_140658140<0x108> > tOptional80;     // 0x080
    Buffer_140658140 tThird;                                      // 0x190
    char aPad1A8[0x40];
    Optional_140658140<Entry_140658140> tOptional1E8;             // 0x1E8
    Optional_140658140<Inline_140658140<0x10> > tOptional240;     // 0x240
};

struct Record_1407B9060
{
    Record_1407B9060& Assign(Record_1407B9060& tOther);   // 0x00000001407B9060
};
struct Object_140658140;
void sub_0000000140658140(Object_140658140* pThis);   // 0x0000000140658140
struct Record_1407B8F80
{
    char aBytes[0x258];

    Record_1407B8F80(Record_1407B8F80&& tOther);   // 0x00000001407B8F80
    ~Record_1407B8F80() { sub_0000000140658140(reinterpret_cast<Object_140658140*>(this)); }
    Record_1407B8F80& operator=(Record_1407B8F80&& tOther)
    {
        reinterpret_cast<Record_1407B9060*>(this)->Assign(reinterpret_cast<Record_1407B9060&>(tOther));
        return *this;
    }
};
// The record whose destructor the original has inline in the second loop and calls in the first.
struct Held
{
    union { Record_1407B8F80 tRecord; };

    Held(Record_1407B8F80&& tOther) { new (&tRecord) Record_1407B8F80(static_cast<Record_1407B8F80&&>(tOther)); }
    ~Held() { reinterpret_cast<Members_140658140&>(tRecord).~Members_140658140(); }
};
struct Less
{
    char cUnused;                           // 0x00, passed along and never read

    Less(char c) : cUnused(c) {}
};
void sub_00000001407B9510(Record_1407B8F80* pFirst, long long nHole, long long nCount, Record_1407B8F80&& tValue, Less tLess);   // 0x00000001407B9510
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
            sub_00000001407B9510(pFirst, nHole, nCount, static_cast<T&&>(tValue), tLess);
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
        sub_00000001407B9510(pFirst, 0, pLast - pFirst, static_cast<T&&>(tHeld.tRecord), tLess);
    }
}

// Sorts with a heap: the whole range is made one, then its largest entry goes to the end each time.
// 0x00000001407B8D40
void sub_00000001407B8D40(Record_1407B8F80* pFirst, Record_1407B8F80* pLast, Less tLess)
{
    MakeHeap(pFirst, pLast, tLess);
    SortHeap(pFirst, pLast, tLess);
}
