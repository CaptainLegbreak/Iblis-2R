#include <intrin.h>

struct ReadWriteLock_140782640
{
    long volatile nState;
};
struct ReadGuard_140782640
{
    ReadWriteLock_140782640* pLock;

    ReadGuard_140782640(ReadWriteLock_140782640* pTheLock);   // 0x0000000140782640
    __forceinline ~ReadGuard_140782640()
    {
        _mm_mfence();
        _InterlockedDecrement(&pLock->nState);
    }
};

// An index into an array; a function that finds nothing returns the shared invalid index.
struct Index_140782400
{
    int nValue;
};
extern Index_140782400 g_0000000141C48F60;   // 0x0000000141C48F60
// iblis: differs the invalid index is an index object, not a plain int: read as one, the compiler keeps it in eax as the original does

// A bound callback: an object and the function to call on it.
struct Callback_140782400
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void* pObject);   // 0x08

    __forceinline Callback_140782400() : pObject(nullptr), pfnCall(nullptr) {}
    __forceinline Callback_140782400(const Callback_140782400& tOther) : pObject(nullptr), pfnCall(nullptr)
    {
        pfnCall = tOther.pfnCall;
        pObject = tOther.pObject;
    }
    __forceinline Callback_140782400& operator=(const Callback_140782400& tOther)
    {
        pfnCall = tOther.pfnCall;
        pObject = tOther.pObject;
        return *this;
    }
    __forceinline bool operator==(const Callback_140782400& tOther) const
    {
        return pObject == tOther.pObject && pfnCall == tOther.pfnCall;
    }
    __forceinline void Clear()
    {
        pfnCall = nullptr;
        pObject = nullptr;
    }
    bool IsEmpty() const;
};

extern Callback_140782400 g_0000000141F78F68;   // 0x0000000141F78F68
__forceinline bool Callback_140782400::IsEmpty() const { return *this == g_0000000141F78F68; }

struct Place_140782400 {};
__forceinline void* operator new(unsigned long long, void* pMemory, Place_140782400) noexcept { return pMemory; }
__forceinline void operator delete(void*, void*, Place_140782400) noexcept {}

struct SmallArray_000000014077BB60;
void sub_000000014077BB60(SmallArray_000000014077BB60* pArray);   // 0x000000014077BB60

// A growable array that keeps its first sixteen elements inside itself.
struct SmallArray_140782800
{
    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        struct
        {
            Callback_140782400* pElements;  // 0x08
            unsigned int nCapacity;         // 0x10
        } tHeap;
        unsigned char aInline[16 * 0x10 + 7];
    };

    bool sub_0000000140782800(unsigned int nNew);   // 0x0000000140782800

    __forceinline SmallArray_140782800() : nCountAndFlag(0) {}
    __forceinline ~SmallArray_140782800() { sub_000000014077BB60((SmallArray_000000014077BB60*)this); }
    __forceinline bool IsHeap() const { return (unsigned char)(nCountAndFlag >> 31) != 0; }
    __forceinline unsigned int Count() const { return nCountAndFlag & 0x7FFFFFFF; }
    __forceinline void SetCount(unsigned int nNew) { nCountAndFlag = (nCountAndFlag & 0x80000000) | nNew; }
    __forceinline unsigned int Capacity() const 
    {
        unsigned int nCapacity = 16;
        if (IsHeap())
            nCapacity = tHeap.nCapacity;
        return nCapacity;
    }
    __forceinline void Reserve(unsigned int nNew)
    {
        if (nNew > (!IsHeap() ? 16 : tHeap.nCapacity))
            sub_0000000140782800(nNew);
    }
    __forceinline Callback_140782400* Elements()
    {
        return (nCountAndFlag & 0x80000000) ? tHeap.pElements : (Callback_140782400*)(((unsigned long long)aInline + 7) & ~7ull);
    }
    __forceinline Index_140782400 Find(const Callback_140782400& tWanted)
    {
        for (unsigned int i = 0; i < Count(); ++i)
        {
            Callback_140782400* pElements = Elements();
            if (pElements[i].pObject == tWanted.pObject && pElements[i].pfnCall == tWanted.pfnCall)
                return Index_140782400{(int)i};
        }
        return g_0000000141C48F60;
    }
    Index_140782400 sub_0000000140782730(const Callback_140782400& tNew);   // 0x0000000140782730
};

struct CallbackList_140782400
{
    Callback_140782400* pElements;          // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    ReadWriteLock_140782640 tLock;          // 0x10
    unsigned int volatile nVersion;         // 0x14

    void sub_0000000140782400();
};

// Walks a callback list that may change while its callbacks run.
struct Iterator_140782400
{
    CallbackList_140782400* pList;          // 0x000
    SmallArray_140782800 tVisited;          // 0x008
    Callback_140782400 tCurrent;            // 0x118
    unsigned int nIndex;                    // 0x128
    unsigned int nVersion;                  // 0x12C

    __forceinline void Pick()
    {
        ReadGuard_140782640 tGuard(&pList->tLock);
        unsigned int nCount = pList->nCount;
        if (nVersion != pList->nVersion)
        {
            for (unsigned int i = 0; i < nCount; ++i)
            {
                Callback_140782400& tCallback = pList->pElements[i];
                if (tVisited.Find(tCallback).nValue == g_0000000141C48F60.nValue)
                {
                    tCurrent = tCallback;
                    nIndex = i;
                    break;
                }
            }
        }
        else if (nIndex < nCount)
            tCurrent = pList->pElements[nIndex];
    }

    __forceinline explicit Iterator_140782400(CallbackList_140782400* pTheList) : pList(pTheList), nIndex(0)
    {
        ReadGuard_140782640 tGuard(&pTheList->tLock);
        nVersion = pList->nVersion;
        tVisited.Reserve(pList->nCount);
    }
    // Steps to the next callback that has not run yet; false when there is none.
    __forceinline bool Next()
    {
        tCurrent.Clear();
        Pick();
        if (tCurrent.IsEmpty())
            return false;
        tVisited.sub_0000000140782730(tCurrent);
        ++nIndex;
        return true;
    }
};

// Calls every callback of the list.
// 0x0000000140782400
void CallbackList_140782400::sub_0000000140782400()
{
    if (nCount)
    {
        Iterator_140782400 tIterator(this);
        while (tIterator.Next())
            tIterator.tCurrent.pfnCall(tIterator.tCurrent.pObject);
    }
}
