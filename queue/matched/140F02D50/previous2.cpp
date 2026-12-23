#include <intrin.h>

struct ReadWriteLock_1407F3760
{
    long volatile nState;
};
struct ReadGuard_1407F3760
{
    ReadWriteLock_1407F3760* pLock;

    ReadGuard_1407F3760(ReadWriteLock_1407F3760* pTheLock);   // 0x00000001407F3760
    __forceinline ~ReadGuard_1407F3760()
    {
        _mm_mfence();
        _InterlockedDecrement(&pLock->nState);
    }
};

// An index into an array; a function that finds nothing returns the shared invalid index.
struct Index_140F06530
{
    int nValue;
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int: read as one, the compiler keeps it in eax as the original does

// A bound callback: an object and the function to call on it.
struct Callback_140F06530
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void* pObject, void* pArgument);   // 0x08

    __forceinline Callback_140F06530() : pObject(nullptr), pfnCall(nullptr) {}
    __forceinline Callback_140F06530(const Callback_140F06530& tOther) : pObject(nullptr), pfnCall(nullptr)
    {
        pfnCall = tOther.pfnCall;
        pObject = tOther.pObject;
    }
    __forceinline Callback_140F06530& operator=(const Callback_140F06530& tOther)
    {
        pfnCall = tOther.pfnCall;
        pObject = tOther.pObject;
        return *this;
    }
    __forceinline bool operator==(const Callback_140F06530& tOther) const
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

extern Callback_140F06530 g_0000000142621B98;   // 0x0000000142621B98
__forceinline bool Callback_140F06530::IsEmpty() const { return *this == g_0000000142621B98; }

struct Place_140F06530 {};
__forceinline void* operator new(unsigned long long, void* pMemory, Place_140F06530) noexcept { return pMemory; }
__forceinline void operator delete(void*, void*, Place_140F06530) noexcept {}

// A growable array that keeps its first sixteen elements inside itself.
struct SmallArray_1407F3920
{
    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        struct
        {
            Callback_140F06530* pElements;  // 0x08
            unsigned int nCapacity;         // 0x10
        } tHeap;
        unsigned char aInline[16 * 0x10 + 7];
    };

    bool sub_00000001407F3920(unsigned int nNew);   // 0x00000001407F3920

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
    __forceinline Callback_140F06530* Elements()
    {
        return (nCountAndFlag & 0x80000000) ? tHeap.pElements : (Callback_140F06530*)(((unsigned long long)aInline + 7) & ~7ull);
    }
    __forceinline Index_140F06530 Find(const Callback_140F06530& tWanted)
    {
        for (unsigned int i = 0; i < Count(); ++i)
        {
            Callback_140F06530* pElements = Elements();
            if (pElements[i].pObject == tWanted.pObject && pElements[i].pfnCall == tWanted.pfnCall)
                return Index_140F06530{(int)i};
        }
        return (*(Index_140F06530*)&g_0000000141D38140);
    }
    __forceinline Index_140F06530 Add(const Callback_140F06530& tNew)
    {
        unsigned int nOld = Count();
        if (nOld >= Capacity())
        {
            unsigned int nNeed = nOld + 1;
            if (nNeed > 16 || IsHeap())
            {
                unsigned int nGrown = nNeed + (nNeed >> 1) + 8;
                if (nGrown < nNeed || !sub_00000001407F3920(nGrown))
                    return (*(Index_140F06530*)&g_0000000141D38140);
            }
        }
        SetCount(nOld + 1);
        new (Elements() + nOld, Place_140F06530()) Callback_140F06530(tNew);
        return Index_140F06530{(int)nOld};
    }
};

struct CallbackList_140F06530
{
    Callback_140F06530* pElements;          // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    ReadWriteLock_1407F3760 tLock;          // 0x10
    unsigned int volatile nVersion;         // 0x14
};

// Walks a callback list that may change while its callbacks run.
struct Iterator_140F06530
{
    CallbackList_140F06530* pList;          // 0x000
    SmallArray_1407F3920 tVisited;          // 0x008
    Callback_140F06530 tCurrent;            // 0x118
    unsigned int nIndex;                    // 0x128
    unsigned int nVersion;                  // 0x12C

    __forceinline void Pick()
    {
        ReadGuard_1407F3760 tGuard(&pList->tLock);
        CallbackList_140F06530& tList = *pList;
        unsigned int nListVersion = tList.nVersion;
        unsigned int nCount = tList.nCount;
        if (nVersion != nListVersion)
        {
            for (unsigned int i = 0; i < nCount; ++i)
            {
                Callback_140F06530& tCallback = pList->pElements[i];
                if (tVisited.Find(tCallback).nValue == (*(Index_140F06530*)&g_0000000141D38140).nValue)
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

    bool sub_0000000140F06530();   // 0x0000000140F06530
};

struct SmallArray_00000001407ECC80;
void sub_00000001407ECC80(SmallArray_00000001407ECC80* pArray);   // 0x00000001407ECC80
// iblis: differs the visited set of the iterator, a small array of callbacks
struct Ref_140F05F80;
Ref_140F05F80* sub_0000000140F05F80(Ref_140F05F80* pRef);   // 0x0000000140F05F80
struct Shared_0000000140F07420;
void sub_0000000140F07420(Shared_0000000140F07420** ppShared);   // 0x0000000140F07420

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

// Runs every callback once, though the list may change while they run.
struct Walker_140F02D50 : Iterator_140F06530
{
    __forceinline explicit Walker_140F02D50(CallbackList_140F06530* p)
    {
        pList = p;
        tVisited.nCountAndFlag = 0;
        tCurrent.pObject = nullptr;
        tCurrent.pfnCall = nullptr;
        nIndex = 0;
        ReadGuard_1407F3760 tGuard(&p->tLock);
        nVersion = pList->nVersion;
        unsigned int nCapacity = tVisited.tHeap.nCapacity;
        unsigned int nCount = pList->nCount;
        if (!tVisited.IsHeap())
            nCapacity = 16;
        if (nCount > nCapacity)
            tVisited.sub_00000001407F3920(nCount);
    }
    __forceinline ~Walker_140F02D50() { sub_00000001407ECC80(reinterpret_cast<SmallArray_00000001407ECC80*>(&tVisited)); }
};

struct Owner_140F02D50
{
    char pad000[0x14];
    unsigned short nFlags;                  // 0x14
    char pad016[0xB8 - 0x16];
    CallbackList_140F06530 tListeners;      // 0xB8
    char pad0D0[0x148 - 0xD0];
    _RTL_SRWLOCK tLock;                     // 0x148
    Shared_0000000140F07420* pShared;       // 0x150
    char aRef[8];                           // 0x158
};

// Drops the pending reference and shared object under the lock, tells every listener, then clears flag 0x10.
// 0x0000000140F02D50
void sub_0000000140F02D50(Owner_140F02D50* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    sub_0000000140F05F80(reinterpret_cast<Ref_140F05F80*>(pThis->aRef));
    sub_0000000140F07420(&pThis->pShared);
    ReleaseSRWLockExclusive(&pThis->tLock);
    CallbackList_140F06530* pListeners = &pThis->tListeners;
    if (pListeners->nCount)
    {
        Walker_140F02D50 tWalker(pListeners);
        while (tWalker.sub_0000000140F06530())
            tWalker.tCurrent.pfnCall(tWalker.tCurrent.pObject, pThis);
    }
    pThis->nFlags &= 0xFFEF;
}
