#include <new>
#include <atomic>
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
struct Callback_140F05EB0
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void* pObject, void* pArgument);   // 0x08

    __forceinline Callback_140F05EB0() : pObject(nullptr), pfnCall(nullptr) {}
};

struct SmallArray_00000001407ECC80;
void sub_00000001407ECC80(SmallArray_00000001407ECC80* pArray);   // 0x00000001407ECC80

// A growable array that keeps its first sixteen elements inside itself.
struct SmallArray_1407F3920
{
    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        struct
        {
            Callback_140F05EB0* pElements;  // 0x08
            unsigned int nCapacity;         // 0x10
        } tHeap;
        unsigned char aInline[16 * 0x10 + 7];
    };

    bool sub_00000001407F3920(unsigned int nNew);   // 0x00000001407F3920

    __forceinline SmallArray_1407F3920() : nCountAndFlag(0) {}
    __forceinline ~SmallArray_1407F3920() { sub_00000001407ECC80((SmallArray_00000001407ECC80*)this); }
    __forceinline bool IsHeap() const { return (nCountAndFlag & 0x80000000) != 0; }
    __forceinline unsigned int Capacity() const { return !IsHeap() ? 16 : tHeap.nCapacity; }
    __forceinline void Reserve(unsigned int nNew)
    {
        if (nNew > Capacity())
            sub_00000001407F3920(nNew);
    }
};

struct CallbackList_140F05FF0
{
    Callback_140F05EB0* pElements;          // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    ReadWriteLock_1407F3760 tLock;          // 0x10
    unsigned int volatile nVersion;     // 0x14

    void sub_0000000140F05FF0(void* pArgument);
};

// Walks a callback list that may change while its callbacks run.
struct Iterator_140F05FF0
{
    CallbackList_140F05FF0* pList;          // 0x000
    SmallArray_1407F3920 tVisited;          // 0x008
    Callback_140F05EB0 tCurrent;            // 0x118
    unsigned int nIndex;                    // 0x128
    unsigned int nVersion;                  // 0x12C

    __forceinline explicit Iterator_140F05FF0(CallbackList_140F05FF0* pTheList) : pList(pTheList), nIndex(0)
    {
        ReadGuard_1407F3760 tGuard(&pTheList->tLock);
        nVersion = pList->nVersion;
        tVisited.Reserve(pList->nCount);
    }

    bool Next();   // 0x0000000140F06740
};


extern unsigned int g_0000000141D38140;                 // 0x0000000141D38140: the index Find returns when nothing matches
extern Callback_140F05EB0 g_0000000142621B58;           // 0x0000000142621B58: the empty callback

__forceinline Callback_140F05EB0* Data_140F06740(SmallArray_1407F3920& tArray, unsigned int nRaw)
{
    return (int)nRaw < 0 ? tArray.tHeap.pElements
        : reinterpret_cast<Callback_140F05EB0*>((reinterpret_cast<unsigned long long>(tArray.aInline) + 7) & ~7ull);
}

// The index of a callback in the visited set, or the not-found index.
__forceinline unsigned int Find_140F06740(SmallArray_1407F3920& tArray, unsigned int nRaw, unsigned int nCount, const Callback_140F05EB0* pCallback)
{
    for (unsigned int j = 0; j < nCount; ++j)
    {
        Callback_140F05EB0* pData = Data_140F06740(tArray, tArray.nCountAndFlag);
        if (pData[j].pObject == pCallback->pObject && pData[j].pfnCall == pCallback->pfnCall)
            return j;
    }
    return g_0000000141D38140;
}

// Appends a callback to the visited set, growing it when it is full; a failed growth drops the callback.
__forceinline void PushBack_140F06740(SmallArray_1407F3920& tArray, const Callback_140F05EB0& tCallback)
{
    unsigned int nCount = tArray.nCountAndFlag & 0x7FFFFFFF;
    if (nCount >= tArray.Capacity())
    {
        unsigned int nNew = nCount + 1;
        if (nNew > 16 || tArray.IsHeap())
        {
            unsigned int nGrow = nNew + 8 + nNew / 2;
            if (nGrow < nNew || !tArray.sub_00000001407F3920(nGrow))
                return;
        }
    }
    tArray.nCountAndFlag = (tArray.nCountAndFlag & 0x80000000) | (nCount + 1);
    Callback_140F05EB0* pSlot = &Data_140F06740(tArray, tArray.nCountAndFlag)[nCount];
    if (pSlot)
    {
        new (pSlot) Callback_140F05EB0();
        pSlot->pfnCall = tCallback.pfnCall;
        pSlot->pObject = tCallback.pObject;
    }
}

// Takes the next callback not visited yet. When the list has changed since the walk began (its version moved), it
// searches the list from the start for the first callback that is not in the visited set; otherwise it takes the
// one at the current index. The callback found is added to the visited set.
// 0x0000000140F06740
bool Iterator_140F05FF0::Next()
{
    tCurrent.pfnCall = nullptr;
    tCurrent.pObject = nullptr;
    {
        ReadGuard_1407F3760 tGuard(&pList->tLock);
        unsigned int nCount = pList->nCount;
        if (nVersion != pList->nVersion)
        {
            for (unsigned int i = 0; i < nCount; ++i)
            {
                Callback_140F05EB0* pCallback = &pList->pElements[i];
                unsigned int nRaw = tVisited.nCountAndFlag;
                if (Find_140F06740(tVisited, nRaw, nRaw & 0x7FFFFFFF, pCallback) == g_0000000141D38140)
                {
                    tCurrent.pfnCall = pCallback->pfnCall;
                    tCurrent.pObject = pCallback->pObject;
                    _ReadWriteBarrier();
                    nIndex = i;
                    break;
                }
            }
        }
        else if (nIndex < nCount)
        {
        {
            Callback_140F05EB0* pCallback = &pList->pElements[nIndex];
            tCurrent.pfnCall = pCallback->pfnCall;
            tCurrent.pObject = pCallback->pObject;
        }
        }
    }
    if (tCurrent.pObject == g_0000000142621B58.pObject && tCurrent.pfnCall == g_0000000142621B58.pfnCall)
        return false;
    PushBack_140F06740(tVisited, tCurrent);
    ++nIndex;
    return true;
}
