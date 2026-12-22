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

// A bound callback: an object and the function to call on it.
struct Callback_140F06950
{
    void* pObject;                          // 0x00
    void* pfnCall;                          // 0x08

    __forceinline Callback_140F06950() : pObject(nullptr), pfnCall(nullptr) {}
    __forceinline Callback_140F06950(const Callback_140F06950& other) : pObject(nullptr), pfnCall(nullptr) { *this = other; }
    __forceinline Callback_140F06950& operator=(const Callback_140F06950& other)
    {
        pfnCall = other.pfnCall;
        pObject = other.pObject;
        return *this;
    }
    __forceinline bool operator==(const Callback_140F06950& other) const { return pObject == other.pObject && pfnCall == other.pfnCall; }
};
extern const Callback_140F06950 g_0000000142621B48;   // 0x0000000142621B48
extern int g_0000000141D38140;   // 0x0000000141D38140

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// A growable array that keeps its first sixteen elements inside itself.
struct SmallArray_1407F3920
{
    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        struct
        {
            Callback_140F06950* pElements;  // 0x08
            unsigned int nCapacity;         // 0x10
        } tHeap;
        unsigned char aInline[16 * sizeof(Callback_140F06950) + 7];
    };

    bool sub_00000001407F3920(unsigned int nNew);   // 0x00000001407F3920

    __forceinline bool IsHeap() const { return (nCountAndFlag & 0x80000000) != 0; }
    __forceinline unsigned int Count() const { return nCountAndFlag & 0x7FFFFFFF; }
    __forceinline Callback_140F06950* Elements() { return (nCountAndFlag & 0x80000000) ? tHeap.pElements : (Callback_140F06950*)(((unsigned long long)aInline + 7) & ~7ull); }

    __forceinline unsigned int Find(const Callback_140F06950& tValue)
    {
        unsigned int nFound = g_0000000141D38140;
        unsigned int nCount = Count();
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const Callback_140F06950* pElements = Elements();
            if (pElements[i].pObject == tValue.pObject && pElements[i].pfnCall == tValue.pfnCall)
            {
                nFound = i;
                break;
            }
        }
        return nFound;
    }
    __forceinline bool Reserve(unsigned int nNeeded)
    {
        if (nNeeded <= 16 && !IsHeap())
            return true;
        unsigned int nNew = nNeeded + 8 + nNeeded / 2;
        return nNew >= nNeeded && sub_00000001407F3920(nNew);
    }
    __forceinline void Add(const Callback_140F06950& tValue)
    {
        unsigned int nCount = Count();
        unsigned int nCapacity = 16;
        if (IsHeap())
            nCapacity = tHeap.nCapacity;
        if (nCount < nCapacity || Reserve(nCount + 1))
        {
            nCountAndFlag = (nCountAndFlag & 0x80000000) | (nCount + 1);
            new (&Elements()[nCount]) Callback_140F06950(tValue);
        }
    }
};

// The list of callbacks: its version changes whenever one is added or removed.
struct CallbackList_140F06950
{
    Callback_140F06950* pElements;          // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    ReadWriteLock_1407F3760 tLock;          // 0x10
    unsigned int volatile nVersion;         // 0x14
};

// Walks a callback list that may change while its callbacks run: each callback is given once.
struct Iterator_140F06950
{
    CallbackList_140F06950* pList;          // 0x000
    SmallArray_1407F3920 tVisited;          // 0x008
    Callback_140F06950 tCurrent;            // 0x118
    unsigned int nIndex;                    // 0x128
    unsigned int nVersion;                  // 0x12C

    bool Next();
};

// Takes the next callback that was not given yet; false at the end.
// 0x0000000140F06950
bool Iterator_140F06950::Next()
{
    tCurrent = Callback_140F06950();
    {
        ReadGuard_1407F3760 tGuard(&pList->tLock);
        unsigned int nCount = pList->nCount;
        if (nVersion != pList->nVersion)
        {
            for (unsigned int i = 0; i < nCount; ++i)
            {
                const Callback_140F06950& tCallback = pList->pElements[i];
                if (tVisited.Find(tCallback) == g_0000000141D38140)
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
    if (tCurrent == g_0000000142621B48)
        return false;
    tVisited.Add(tCurrent);
    ++nIndex;
    return true;
}
