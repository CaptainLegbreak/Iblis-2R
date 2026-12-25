#include <atomic>
#include <intrin.h>

// An id: one number in a struct of its own.
struct Id_140E81A00
{
    int nValue;
};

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
struct Callback_140E81B80
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void* pObject, void* pArg1, void* pArg2, int nArg3, Id_140E81A00 tArg4, int nArg5, void* pArg6, void* pArg7, void* pArg8);   // 0x08

    __forceinline Callback_140E81B80() : pObject(nullptr), pfnCall(nullptr) {}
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
            Callback_140E81B80* pElements;  // 0x08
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

struct CallbackList_140E81A00
{
    Callback_140E81B80* pElements;          // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    ReadWriteLock_140782640 tLock;          // 0x10
    unsigned int volatile nVersion;     // 0x14

    void sub_0000000140E81A00(void* pArg1, void* pArg2, int nArg3, Id_140E81A00 tArg4, int nArg5, void* pArg6, void* pArg7, void* pArg8);
};

// Walks a callback list that may change while its callbacks run.
struct Iterator_140E81A00
{
    CallbackList_140E81A00* pList;          // 0x000
    SmallArray_140782800 tVisited;          // 0x008
    Callback_140E81B80 tCurrent;            // 0x118
    unsigned int nIndex;                    // 0x128
    unsigned int nVersion;                  // 0x12C

    __forceinline explicit Iterator_140E81A00(CallbackList_140E81A00* pTheList) : pList(pTheList), nIndex(0)
    {
        ReadGuard_140782640 tGuard(&pTheList->tLock);
        nVersion = pList->nVersion;
        tVisited.Reserve(pList->nCount);
    }

    bool Next();   // 0x0000000140E82830
};

// Calls every callback of the list with the eight arguments.
// 0x0000000140E81A00
void CallbackList_140E81A00::sub_0000000140E81A00(void* pArg1, void* pArg2, int nArg3, Id_140E81A00 tArg4, int nArg5, void* pArg6, void* pArg7, void* pArg8)
{
    if (nCount)
    {
        Iterator_140E81A00 tIterator(this);
        while (tIterator.Next())
            tIterator.tCurrent.pfnCall(tIterator.tCurrent.pObject, pArg1, pArg2, nArg3, tArg4, nArg5, pArg6, pArg7, pArg8);
    }
}
