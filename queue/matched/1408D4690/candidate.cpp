#include <atomic>
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Shared_140144890
{
    unsigned int nKey;                      // 0x0000
    char unk0x0004[0x4684];
    std::atomic<long> nRefCount;            // 0x4688
};
void sub_00000001408E62C0(Shared_140144890* pObject);   // 0x00000001408E62C0
struct sub_0000000140BC7BB0_Object;
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern sub_0000000140BC7BB0_Object g_0000000141E4EBB0;   // 0x0000000141E4EBB0
extern _RTL_SRWLOCK g_0000000141E4EC48;   // 0x0000000141E4EC48

inline void Release(Shared_140144890* pObject)
{
    if (pObject && pObject->nRefCount.fetch_sub(1) == 1)
    {
        sub_00000001408E62C0(pObject);
        AcquireSRWLockExclusive(&g_0000000141E4EC48);
        sub_0000000140BC8180(&g_0000000141E4EBB0, reinterpret_cast<char*>(pObject));
        ReleaseSRWLockExclusive(&g_0000000141E4EC48);
    }
}
inline void Put(Shared_140144890* pObject)
{
    AcquireSRWLockExclusive(&g_0000000141E4EC48);
    sub_0000000140BC8180(&g_0000000141E4EBB0, reinterpret_cast<char*>(pObject));
    ReleaseSRWLockExclusive(&g_0000000141E4EC48);
}
inline void Return(Shared_140144890* const& pOld)
{
    sub_00000001408E62C0(pOld);
    Put(pOld);
}
// A counted reference; the sort only moves it.
struct Reference
{
    Shared_140144890* pObject;              // 0x00

    Reference(Reference&& tOther) : pObject(nullptr)
    {
        Shared_140144890* const p = pObject;
        pObject = tOther.pObject;
        tOther.pObject = p;
    }
    ~Reference()
    {
        if (pObject)
        {
            if (pObject->nRefCount.fetch_sub(1) == 1)
                Return(pObject);
        }
    }
    Reference& operator=(Reference&& tOther)
    {
        this->~Reference();
        pObject = tOther.pObject;
        tOther.pObject = nullptr;
        return *this;
    }
};
struct Less
{
    char cUnused;                           // 0x00, passed along and never read
};
// noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void sub_00000001408D4BB0(Reference* pFirst, long long nHole, long long nCount, Reference&& tValue, Less tLess);   // 0x00000001408D4BB0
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
            sub_00000001408D4BB0(pFirst, nHole, nCount, static_cast<T&&>(tValue), tLess);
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
        T tValue(static_cast<T&&>(*pLast));
        *pLast = static_cast<T&&>(*pFirst);
        sub_00000001408D4BB0(pFirst, 0, pLast - pFirst, static_cast<T&&>(tValue), tLess);
    }
}

// Sorts with a heap: the whole range is made one, then its largest entry goes to the end each time.
// 0x00000001408D4690
void sub_00000001408D4690(Reference* pFirst, Reference* pLast, Less tLess)
{
    MakeHeap(pFirst, pLast, tLess);
    SortHeap(pFirst, pLast, tLess);
}
