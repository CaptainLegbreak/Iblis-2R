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
struct Index_140F17A50
{
    int nValue;
};
extern Index_140F17A50 g_0000000141C48F60;   // 0x0000000141C48F60
// iblis: differs the invalid index is an index object, not a plain int: read as one, the compiler keeps it in eax as the original does

// A bound callback: an object and the function to call on it.
struct Callback_140F17A50
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void* pObject, void* pArgument);   // 0x08

    __forceinline Callback_140F17A50() : pObject(nullptr), pfnCall(nullptr) {}
    __forceinline Callback_140F17A50(const Callback_140F17A50& tOther) : pObject(nullptr), pfnCall(nullptr)
    {
        pfnCall = tOther.pfnCall;
        pObject = tOther.pObject;
    }
    __forceinline Callback_140F17A50& operator=(const Callback_140F17A50& tOther)
    {
        pfnCall = tOther.pfnCall;
        pObject = tOther.pObject;
        return *this;
    }
    __forceinline bool operator==(const Callback_140F17A50& tOther) const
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

extern Callback_140F17A50 g_0000000142532168;   // 0x0000000142532168
__forceinline bool Callback_140F17A50::IsEmpty() const { return *this == g_0000000142532168; }

struct Place_140F17A50 {};
__forceinline void* operator new(unsigned long long, void* pMemory, Place_140F17A50) noexcept { return pMemory; }
__forceinline void operator delete(void*, void*, Place_140F17A50) noexcept {}

// A growable array that keeps its first sixteen elements inside itself.
struct SmallArray_140782800
{
    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        struct
        {
            Callback_140F17A50* pElements;  // 0x08
            unsigned int nCapacity;         // 0x10
        } tHeap;
        unsigned char aInline[16 * 0x10 + 7];
    };

    bool sub_0000000140782800(unsigned int nNew);   // 0x0000000140782800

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
    __forceinline Callback_140F17A50* Elements()
    {
        return (nCountAndFlag & 0x80000000) ? tHeap.pElements : (Callback_140F17A50*)(((unsigned long long)aInline + 7) & ~7ull);
    }
    __forceinline Index_140F17A50 Find(const Callback_140F17A50& tWanted)
    {
        for (unsigned int i = 0; i < Count(); ++i)
        {
            Callback_140F17A50* pElements = Elements();
            if (pElements[i].pObject == tWanted.pObject && pElements[i].pfnCall == tWanted.pfnCall)
                return Index_140F17A50{(int)i};
        }
        return g_0000000141C48F60;
    }
    __forceinline Index_140F17A50 Add(const Callback_140F17A50& tNew)
    {
        unsigned int nOld = Count();
        if (nOld >= Capacity())
        {
            unsigned int nNeed = nOld + 1;
            if (nNeed > 16 || IsHeap())
            {
                unsigned int nGrown = nNeed + (nNeed >> 1) + 8;
                if (nGrown < nNeed || !sub_0000000140782800(nGrown))
                    return g_0000000141C48F60;
            }
        }
        SetCount(nOld + 1);
        new (Elements() + nOld, Place_140F17A50()) Callback_140F17A50(tNew);
        return Index_140F17A50{(int)nOld};
    }
};

struct CallbackList_140F17A50
{
    Callback_140F17A50* pElements;          // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    ReadWriteLock_140782640 tLock;          // 0x10
    unsigned int volatile nVersion;         // 0x14
};

// Walks a callback list that may change while its callbacks run.
struct Iterator_140F17A50
{
    CallbackList_140F17A50* pList;          // 0x000
    SmallArray_140782800 tVisited;          // 0x008
    Callback_140F17A50 tCurrent;            // 0x118
    unsigned int nIndex;                    // 0x128
    unsigned int nVersion;                  // 0x12C

    __forceinline void Pick()
    {
        ReadGuard_140782640 tGuard(&pList->tLock);
        CallbackList_140F17A50& tList = *pList;
        unsigned int nListVersion = tList.nVersion;
        unsigned int nCount = tList.nCount;
        if (nVersion != nListVersion)
        {
            for (unsigned int i = 0; i < nCount; ++i)
            {
                Callback_140F17A50& tCallback = pList->pElements[i];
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

    bool sub_0000000140F17A50();
};

// Steps to the next callback that has not run yet; false when there is none.
// 0x0000000140F17A50
bool Iterator_140F17A50::sub_0000000140F17A50()
{
    tCurrent.Clear();
    Pick();
    if (tCurrent.IsEmpty())
        return false;
    tVisited.Add(tCurrent);
    ++nIndex;
    return true;
}
