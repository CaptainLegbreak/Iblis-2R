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
struct Callback_140F9E8D0
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void* pObject, void* pArgument);   // 0x08

    __forceinline Callback_140F9E8D0() : pObject(nullptr), pfnCall(nullptr) {}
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
            Callback_140F9E8D0* pElements;  // 0x08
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

struct CallbackList_140F9E8D0
{
    Callback_140F9E8D0* pElements;          // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    ReadWriteLock_1407F3760 tLock;          // 0x10
    unsigned int volatile nVersion;     // 0x14

    void Call(void* pArgument);
};

// Walks a callback list that may change while its callbacks run.
struct Iterator_140F9E8D0
{
    CallbackList_140F9E8D0* pList;          // 0x000
    SmallArray_1407F3920 tVisited;          // 0x008
    Callback_140F9E8D0 tCurrent;            // 0x118
    unsigned int nIndex;                    // 0x128
    unsigned int nVersion;                  // 0x12C

    __forceinline explicit Iterator_140F9E8D0(CallbackList_140F9E8D0* pTheList) : pList(pTheList), nIndex(0)
    {
        ReadGuard_1407F3760 tGuard(&pTheList->tLock);
        nVersion = pList->nVersion;
        tVisited.Reserve(pList->nCount);
    }

    bool sub_0000000140F9E9B0();   // 0x0000000140F9E9B0
};

// Calls every callback of the list.
inline void CallbackList_140F9E8D0::Call(void* pArgument)
{
    if (nCount)
    {
        Iterator_140F9E8D0 tIterator(this);
        while (tIterator.sub_0000000140F9E9B0())
            tIterator.tCurrent.pfnCall(tIterator.tCurrent.pObject, pArgument);
    }
}

struct Object_140F9E8D0
{
    char unk0x00[0x88];
    CallbackList_140F9E8D0 tCallbacks;     // 0x88
};

void sub_00000001407EC940(void* pObject);   // 0x00000001407EC940
// iblis: differs takes the object, which other units' callers leave out

// Tells the listeners, then runs the object's own handler; always true.
// 0x0000000140F9E8D0
bool sub_0000000140F9E8D0(Object_140F9E8D0* pThis)
{
    pThis->tCallbacks.Call(pThis);
    sub_00000001407EC940(pThis);
    return true;
}
