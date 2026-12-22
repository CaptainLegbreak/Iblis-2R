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
struct Callback_140F92B00
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void* pObject, unsigned int nArgument);   // 0x08

    __forceinline Callback_140F92B00() : pObject(nullptr), pfnCall(nullptr) {}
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
            Callback_140F92B00* pElements;  // 0x08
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

struct CallbackList_140F92B00
{
    Callback_140F92B00* pElements;          // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    ReadWriteLock_1407F3760 tLock;          // 0x10
    unsigned int volatile nVersion;     // 0x14

    void Call(unsigned int nArgument);
};

// Walks a callback list that may change while its callbacks run.
struct Iterator_140F92B00
{
    CallbackList_140F92B00* pList;          // 0x000
    SmallArray_1407F3920 tVisited;          // 0x008
    Callback_140F92B00 tCurrent;            // 0x118
    unsigned int nIndex;                    // 0x128
    unsigned int nVersion;                  // 0x12C

    __forceinline explicit Iterator_140F92B00(CallbackList_140F92B00* pTheList) : pList(pTheList), nIndex(0)
    {
        ReadGuard_1407F3760 tGuard(&pTheList->tLock);
        nVersion = pList->nVersion;
        tVisited.Reserve(pList->nCount);
    }

    bool sub_0000000140F97520();   // 0x0000000140F97520
};

// Calls every callback of the list.
inline void CallbackList_140F92B00::Call(unsigned int nArgument)
{
    if (nCount)
    {
        Iterator_140F92B00 tIterator(this);
        while (tIterator.sub_0000000140F97520())
            tIterator.tCurrent.pfnCall(tIterator.tCurrent.pObject, nArgument);
    }
}

struct Object_140F92B00
{
    char unk0x00[0x78];
    unsigned int nArgument;                 // 0x78
    char unk0x7C[0x24];
    CallbackList_140F92B00 tCallbacks;     // 0xA0
};

// Tells the listeners (with the object's number); always true.
// 0x0000000140F92B00
bool sub_0000000140F92B00(Object_140F92B00* pThis)
{
    pThis->tCallbacks.Call(pThis->nArgument);
    return true;
}
