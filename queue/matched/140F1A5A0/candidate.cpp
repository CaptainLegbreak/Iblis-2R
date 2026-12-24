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
struct Callback_140F1A5A0
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void* pObject, void* pArgument);   // 0x08

    __forceinline Callback_140F1A5A0() : pObject(nullptr), pfnCall(nullptr) {}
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
            Callback_140F1A5A0* pElements;  // 0x08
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

struct CallbackList_140F1A5A0
{
    Callback_140F1A5A0* pElements;          // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    ReadWriteLock_140782640 tLock;          // 0x10
    unsigned int volatile nVersion;     // 0x14

    void Call(void* pArgument);
};

// Walks a callback list that may change while its callbacks run.
struct Iterator_140F1A5A0
{
    CallbackList_140F1A5A0* pList;          // 0x000
    SmallArray_140782800 tVisited;          // 0x008
    Callback_140F1A5A0 tCurrent;            // 0x118
    unsigned int nIndex;                    // 0x128
    unsigned int nVersion;                  // 0x12C

    __forceinline explicit Iterator_140F1A5A0(CallbackList_140F1A5A0* pTheList) : pList(pTheList), nIndex(0)
    {
        ReadGuard_140782640 tGuard(&pTheList->tLock);
        nVersion = pList->nVersion;
        tVisited.Reserve(pList->nCount);
    }

    bool sub_0000000140F1A680();   // 0x0000000140F1A680
};

// Calls every callback of the list.
inline void CallbackList_140F1A5A0::Call(void* pArgument)
{
    if (nCount)
    {
        Iterator_140F1A5A0 tIterator(this);
        while (tIterator.sub_0000000140F1A680())
            tIterator.tCurrent.pfnCall(tIterator.tCurrent.pObject, pArgument);
    }
}

struct Object_140F1A5A0
{
    char unk0x00[0x88];
    CallbackList_140F1A5A0 tCallbacks;     // 0x88
};

void sub_000000014077B820(void* pObject);   // 0x000000014077B820
// iblis: differs takes the object, which other units' callers leave out

// Tells the listeners, then runs the object's own handler; always true.
// 0x0000000140F1A5A0
bool sub_0000000140F1A5A0(Object_140F1A5A0* pThis)
{
    pThis->tCallbacks.Call(pThis);
    sub_000000014077B820(pThis);
    return true;
}
