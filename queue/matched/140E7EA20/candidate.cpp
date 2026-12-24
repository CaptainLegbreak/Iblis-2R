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
struct Index_140E82200
{
    int nValue;
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

// A bound callback: an object and the function to call on it.
struct Callback_140E82200
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void* pObject, void* pArgument);   // 0x08

    __forceinline Callback_140E82200() : pObject(nullptr), pfnCall(nullptr) {}
    __forceinline Callback_140E82200(const Callback_140E82200& tOther) : pObject(nullptr), pfnCall(nullptr)
    {
        pfnCall = tOther.pfnCall;
        pObject = tOther.pObject;
    }
    __forceinline Callback_140E82200& operator=(const Callback_140E82200& tOther)
    {
        pfnCall = tOther.pfnCall;
        pObject = tOther.pObject;
        return *this;
    }
    __forceinline bool operator==(const Callback_140E82200& tOther) const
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

extern Callback_140E82200 g_0000000142532038;   // 0x0000000142532038
__forceinline bool Callback_140E82200::IsEmpty() const { return *this == g_0000000142532038; }

struct Place_140E82200 {};
__forceinline void* operator new(unsigned long long, void* pMemory, Place_140E82200) noexcept { return pMemory; }
__forceinline void operator delete(void*, void*, Place_140E82200) noexcept {}

// A growable array that keeps its first sixteen elements inside itself.
struct SmallArray_140782800
{
    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        struct
        {
            Callback_140E82200* pElements;  // 0x08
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
    __forceinline Callback_140E82200* Elements()
    {
        return (nCountAndFlag & 0x80000000) ? tHeap.pElements : (Callback_140E82200*)(((unsigned long long)aInline + 7) & ~7ull);
    }
    __forceinline Index_140E82200 Find(const Callback_140E82200& tWanted)
    {
        for (unsigned int i = 0; i < Count(); ++i)
        {
            Callback_140E82200* pElements = Elements();
            if (pElements[i].pObject == tWanted.pObject && pElements[i].pfnCall == tWanted.pfnCall)
                return Index_140E82200{(int)i};
        }
        return (*(Index_140E82200*)&g_0000000141C48F60);
    }
    __forceinline Index_140E82200 Add(const Callback_140E82200& tNew)
    {
        unsigned int nOld = Count();
        if (nOld >= Capacity())
        {
            unsigned int nNeed = nOld + 1;
            if (nNeed > 16 || IsHeap())
            {
                unsigned int nGrown = nNeed + (nNeed >> 1) + 8;
                if (nGrown < nNeed || !sub_0000000140782800(nGrown))
                    return (*(Index_140E82200*)&g_0000000141C48F60);
            }
        }
        SetCount(nOld + 1);
        new (Elements() + nOld, Place_140E82200()) Callback_140E82200(tNew);
        return Index_140E82200{(int)nOld};
    }
};

struct CallbackList_140E82200
{
    Callback_140E82200* pElements;          // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    ReadWriteLock_140782640 tLock;          // 0x10
    unsigned int volatile nVersion;         // 0x14
};

// Walks a callback list that may change while its callbacks run.
struct Iterator_140E82200
{
    CallbackList_140E82200* pList;          // 0x000
    SmallArray_140782800 tVisited;          // 0x008
    Callback_140E82200 tCurrent;            // 0x118
    unsigned int nIndex;                    // 0x128
    unsigned int nVersion;                  // 0x12C

    __forceinline void Pick()
    {
        ReadGuard_140782640 tGuard(&pList->tLock);
        CallbackList_140E82200& tList = *pList;
        unsigned int nListVersion = tList.nVersion;
        unsigned int nCount = tList.nCount;
        if (nVersion != nListVersion)
        {
            for (unsigned int i = 0; i < nCount; ++i)
            {
                Callback_140E82200& tCallback = pList->pElements[i];
                if (tVisited.Find(tCallback).nValue == (*(Index_140E82200*)&g_0000000141C48F60).nValue)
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

    bool sub_0000000140E82200();   // 0x0000000140E82200
};

struct SmallArray_000000014077BB60;
void sub_000000014077BB60(SmallArray_000000014077BB60* pArray);   // 0x000000014077BB60
// iblis: differs the visited set of the iterator, a small array of callbacks
struct Ref_140E81C50;
Ref_140E81C50* sub_0000000140E81C50(Ref_140E81C50* pRef);   // 0x0000000140E81C50
struct Shared_0000000140E830F0;
void sub_0000000140E830F0(Shared_0000000140E830F0** ppShared);   // 0x0000000140E830F0

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

// Runs every callback once, though the list may change while they run.
struct Walker_140E7EA20 : Iterator_140E82200
{
    __forceinline explicit Walker_140E7EA20(CallbackList_140E82200* p)
    {
        pList = p;
        tVisited.nCountAndFlag = 0;
        tCurrent.pObject = nullptr;
        tCurrent.pfnCall = nullptr;
        nIndex = 0;
        ReadGuard_140782640 tGuard(&p->tLock);
        nVersion = pList->nVersion;
        unsigned int nCapacity = tVisited.tHeap.nCapacity;
        unsigned int nCount = pList->nCount;
        if (!tVisited.IsHeap())
            nCapacity = 16;
        if (nCount > nCapacity)
            tVisited.sub_0000000140782800(nCount);
    }
    __forceinline ~Walker_140E7EA20() { sub_000000014077BB60(reinterpret_cast<SmallArray_000000014077BB60*>(&tVisited)); }
};

struct Owner_140E7EA20
{
    char pad000[0x14];
    unsigned short nFlags;                  // 0x14
    char pad016[0xB8 - 0x16];
    CallbackList_140E82200 tListeners;      // 0xB8
    char pad0D0[0x148 - 0xD0];
    _RTL_SRWLOCK tLock;                     // 0x148
    Shared_0000000140E830F0* pShared;       // 0x150
    char aRef[8];                           // 0x158
};

// Drops the pending reference and shared object under the lock, tells every listener, then clears flag 0x10.
// 0x0000000140E7EA20
void sub_0000000140E7EA20(Owner_140E7EA20* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    sub_0000000140E81C50(reinterpret_cast<Ref_140E81C50*>(pThis->aRef));
    sub_0000000140E830F0(&pThis->pShared);
    ReleaseSRWLockExclusive(&pThis->tLock);
    CallbackList_140E82200* pListeners = &pThis->tListeners;
    if (pListeners->nCount)
    {
        Walker_140E7EA20 tWalker(pListeners);
        while (tWalker.sub_0000000140E82200())
            tWalker.tCurrent.pfnCall(tWalker.tCurrent.pObject, pThis);
    }
    pThis->nFlags &= 0xFFEF;
}
