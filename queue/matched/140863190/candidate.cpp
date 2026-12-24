#include <atomic>
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Shared_14011F490
{
    unsigned int nKey;                      // 0x0000
    char unk0x0004[0x4684];
    std::atomic<long> nRefCount;            // 0x4688
};
void sub_0000000140874E90(Shared_14011F490* pObject);   // 0x0000000140874E90
struct sub_0000000140B4D810_Object;
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
extern sub_0000000140B4D810_Object g_0000000141D5F900;   // 0x0000000141D5F900
extern _RTL_SRWLOCK g_0000000141D5F998;   // 0x0000000141D5F998

inline void Release(Shared_14011F490* pObject)
{
    if (pObject && pObject->nRefCount.fetch_sub(1) == 1)
    {
        sub_0000000140874E90(pObject);
        AcquireSRWLockExclusive(&g_0000000141D5F998);
        sub_0000000140B4DDE0(&g_0000000141D5F900, reinterpret_cast<char*>(pObject));
        ReleaseSRWLockExclusive(&g_0000000141D5F998);
    }
}
inline void Put(Shared_14011F490* pObject)
{
    AcquireSRWLockExclusive(&g_0000000141D5F998);
    sub_0000000140B4DDE0(&g_0000000141D5F900, reinterpret_cast<char*>(pObject));
    ReleaseSRWLockExclusive(&g_0000000141D5F998);
}
inline void Return(Shared_14011F490* const& pOld)
{
    sub_0000000140874E90(pOld);
    Put(pOld);
}
// A counted reference; the sort only moves it.
struct Reference
{
    Shared_14011F490* pObject;              // 0x00

    Reference(Reference&& tOther) : pObject(nullptr)
    {
        Shared_14011F490* const p = pObject;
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
__declspec(noalias) void sub_00000001408636B0(Reference* pFirst, long long nHole, long long nCount, Reference&& tValue, Less tLess);   // 0x00000001408636B0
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
            sub_00000001408636B0(pFirst, nHole, nCount, static_cast<T&&>(tValue), tLess);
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
        sub_00000001408636B0(pFirst, 0, pLast - pFirst, static_cast<T&&>(tValue), tLess);
    }
}

// Sorts with a heap: the whole range is made one, then its largest entry goes to the end each time.
// 0x0000000140863190
void sub_0000000140863190(Reference* pFirst, Reference* pLast, Less tLess)
{
    MakeHeap(pFirst, pLast, tLess);
    SortHeap(pFirst, pLast, tLess);
}
