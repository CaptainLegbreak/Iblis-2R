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

struct CallbackList_140F49390
{
    Callback_140F05EB0* pElements;          // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    ReadWriteLock_1407F3760 tLock;          // 0x10
    unsigned int volatile nVersion;     // 0x14

    void sub_0000000140F49390(void* pArgument);
};

// Walks a callback list that may change while its callbacks run.
struct Iterator_140F49390
{
    CallbackList_140F49390* pList;          // 0x000
    SmallArray_1407F3920 tVisited;          // 0x008
    Callback_140F05EB0 tCurrent;            // 0x118
    unsigned int nIndex;                    // 0x128
    unsigned int nVersion;                  // 0x12C

    __forceinline explicit Iterator_140F49390(CallbackList_140F49390* pTheList) : pList(pTheList), nIndex(0)
    {
        ReadGuard_1407F3760 tGuard(&pTheList->tLock);
        nVersion = pList->nVersion;
        tVisited.Reserve(pList->nCount);
    }

    bool Next();   // 0x0000000140F49460
};

// Calls every callback of the list with pArgument.
// 0x0000000140F49390
void CallbackList_140F49390::sub_0000000140F49390(void* pArgument)
{
    if (nCount)
    {
        Iterator_140F49390 tIterator(this);
        while (tIterator.Next())
            tIterator.tCurrent.pfnCall(tIterator.tCurrent.pObject, pArgument);
    }
}
