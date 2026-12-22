extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// std::atomic as the compiler sees it: a plain access and a barrier the compiler may not move memory accesses across.
template<class T> struct Atomic
{
    T tValue;

    __forceinline operator T() const
    {
        const T t = tValue;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T operator=(T t)
    {
        _ReadWriteBarrier();
        tValue = t;
        return t;
    }
    __forceinline T volatile* operator&() { return &tValue; }
    __forceinline T const volatile* operator&() const { return &tValue; }
};
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_14090FB40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    Atomic<long> nUses;    // 0x08
    Atomic<long> nWeaks;   // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct Handle_1401ADFB0
{
    void* pObject;      // 0x00
    void* pControl;     // 0x08
    Handle_1401ADFB0(const Handle_1401ADFB0& tOther) : pObject(tOther.pObject), pControl(tOther.pControl)
    {
        if (pControl && !((RefCount_14090FB40*)pControl)->IncrefNz())
            pObject = nullptr;
    }
    Handle_1401ADFB0& operator=(const Handle_1401ADFB0& tOther);   // 0x00000001401ADFB0
};

inline void* operator new(unsigned long long nSize, void* pWhere) { return pWhere; }

struct Item_14057EE30;
// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_14057EE30
{
    Item_14057EE30* pFirst;                 // 0x00
    Item_14057EE30* pAssign;                // 0x08
    Item_14057EE30* pLast;                  // 0x10
};
struct Vector_14057EE30
{
    Item_14057EE30* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_14057EE30 InsertGap(Item_14057EE30* pWhere, unsigned long long nCount);   // 0x000000014057EE30
};

typedef Handle_1401ADFB0 T;
__forceinline T* CopyA(const T* p, const T* e, T* d) { for (; p != e; ++p, ++d) *d = *p; return d; }
__forceinline T* CopyU(const T* p, const T* e, T* d) { for (; p != e; ++p, ++d) __assume(d != nullptr), new (d) T(*p); return d; }
__forceinline T* CopyA2(const T* p, const T* e, T* d) { while (p != e) *d++ = *p++; return d; }
__forceinline T* CopyU2(const T* p, const T* e, T* d) { while (p != e) { new ((void*)d) T(*p); ++d; ++p; } return d; }
__forceinline T* CopyA3(const T* p, const T* e, T* d) { for (unsigned long long k = 0; p + k != e; ++k) d[k] = p[k]; return d; }
__forceinline T* CopyAi(const T* p, long long n, T* d) { for (long long k = 0; k < n; ++k) d[k] = p[k]; return d; }
__forceinline T* CopyUi(const T* p, const T* e, T* d) { for (long long k = 0, n = e - p; k < n; ++k) new (d + k) T(p[k]); return d; }
__forceinline void Put(T* d, const T& o) { d->pObject = o.pObject; d->pControl = o.pControl; if (d->pControl && !((RefCount_14090FB40*)d->pControl)->IncrefNz()) d->pObject = nullptr; }
__forceinline void Put2(T* d, const T* o) { d->pObject = o->pObject; void* p = o->pControl; d->pControl = p; if (p && !((RefCount_14090FB40*)p)->IncrefNz()) d->pObject = nullptr; }
// Inserts copies of the handles from pFirst up to pLast before pWhere, and says where the first of them is.
// 0x0000000140920910
Handle_1401ADFB0* sub_0000000140920910(Vector_14057EE30* pVector, Handle_1401ADFB0* pWhere, const Handle_1401ADFB0* pFirst, const Handle_1401ADFB0* pLast)
{
    const unsigned long long nIndex = pWhere - (Handle_1401ADFB0*)pVector->pData;
    const Gap_14057EE30 tGap = pVector->InsertGap((Item_14057EE30*)pWhere, pLast - pFirst);
    Handle_1401ADFB0* pTo = (Handle_1401ADFB0*)tGap.pFirst;
    Handle_1401ADFB0* pRaw = (Handle_1401ADFB0*)tGap.pAssign;
    const long long nAssign = pRaw - pTo;
    if (nAssign != 0)
    {
        const T* pMiddle = pFirst + nAssign;
        const T* p = pFirst;
        if (p != pMiddle)
        {
            const long long nOff = (char*)pTo - (char*)p;
            do
            {
                *(T*)((char*)p + nOff) = *p;
                ++p;
            } while (p != pMiddle);
        }
        pFirst = pMiddle;
    }
    CopyU(pFirst, pLast, pRaw);
    return (Handle_1401ADFB0*)pVector->pData + nIndex;
}
