#include <atomic>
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

// A bound callback: an object and the function to call on it.
struct Callback_140F0E7D0
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void* pObject, unsigned int nArgument);   // 0x08

    __forceinline Callback_140F0E7D0() : pObject(nullptr), pfnCall(nullptr) {}
};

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
            Callback_140F0E7D0* pElements;  // 0x08
            unsigned int nCapacity;         // 0x10
        } tHeap;
        unsigned char aInline[16 * 0x10 + 7];
    };

    bool sub_0000000140782800(unsigned int nNew);   // 0x0000000140782800

    __forceinline SmallArray_140782800() : nCountAndFlag(0) {}
    __forceinline ~SmallArray_140782800() { sub_000000014077BB60((SmallArray_000000014077BB60*)this); }
    __forceinline bool IsHeap() const { return (nCountAndFlag & 0x80000000) != 0; }
    __forceinline unsigned int Capacity() const { return !IsHeap() ? 16 : tHeap.nCapacity; }
    __forceinline void Reserve(unsigned int nNew)
    {
        if (nNew > Capacity())
            sub_0000000140782800(nNew);
    }
};

struct CallbackList_140F0E7D0
{
    Callback_140F0E7D0* pElements;          // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    ReadWriteLock_140782640 tLock;          // 0x10
    unsigned int volatile nVersion;     // 0x14

    void Call(unsigned int nArgument);
};

// Walks a callback list that may change while its callbacks run.
struct Iterator_140F0E7D0
{
    CallbackList_140F0E7D0* pList;          // 0x000
    SmallArray_140782800 tVisited;          // 0x008
    Callback_140F0E7D0 tCurrent;            // 0x118
    unsigned int nIndex;                    // 0x128
    unsigned int nVersion;                  // 0x12C

    __forceinline explicit Iterator_140F0E7D0(CallbackList_140F0E7D0* pTheList) : pList(pTheList), nIndex(0)
    {
        ReadGuard_140782640 tGuard(&pTheList->tLock);
        nVersion = pList->nVersion;
        tVisited.Reserve(pList->nCount);
    }

    bool sub_0000000140F131F0();   // 0x0000000140F131F0
};

// Calls every callback of the list.
inline void CallbackList_140F0E7D0::Call(unsigned int nArgument)
{
    if (nCount)
    {
        Iterator_140F0E7D0 tIterator(this);
        while (tIterator.sub_0000000140F131F0())
            tIterator.tCurrent.pfnCall(tIterator.tCurrent.pObject, nArgument);
    }
}

struct Object_140F0E7D0
{
    char unk0x00[0x78];
    unsigned int nArgument;                 // 0x78
    char unk0x7C[0x24];
    CallbackList_140F0E7D0 tCallbacks;     // 0xA0
};

// Tells the listeners (with the object's number); always true.
// 0x0000000140F0E7D0
bool sub_0000000140F0E7D0(Object_140F0E7D0* pThis)
{
    pThis->tCallbacks.Call(pThis->nArgument);
    return true;
}
