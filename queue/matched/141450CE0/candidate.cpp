#include "D2R/Allocator.h"
#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000141479F00_Object;
void sub_0000000141479F00(sub_0000000141479F00_Object* pObject);   // 0x0000000141479F00

struct Node_141450CE0
{
    Node_141450CE0* pNext;                          // 0x00
    unsigned long long nKey;                        // 0x08
    sub_0000000141479F00_Object* pValue;            // 0x10
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table. The game's iterator orders its node
// pointers (> and <=) where equality would do.
struct Iterator_141450CE0
{
    Node_141450CE0* pNode;
    Node_141450CE0** ppBucket;
    Node_141450CE0** ppEnd;
    Iterator_141450CE0(Node_141450CE0* p, Node_141450CE0** a, Node_141450CE0** b) : pNode(p), ppBucket(a), ppEnd(b) {}
    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
    }
    void Next()
    {
        if (pNode > (Node_141450CE0*)0)
            pNode = pNode->pNext;
        if (pNode <= (Node_141450CE0*)0)
            SkipEmpty();
    }
};
struct Map_141450CE0
{
    unsigned long long nBucketCount;
    Node_141450CE0** ppBuckets;
    unsigned long long nSize;
    float fMaxLoad;

    Iterator_141450CE0 End()
    {
        Node_141450CE0** ppEnd = ppBuckets + nBucketCount;
        return Iterator_141450CE0(nullptr, ppEnd, ppEnd);
    }
    Iterator_141450CE0 Begin()
    {
        Node_141450CE0** ppEnd = ppBuckets + nBucketCount;
        if (ppBuckets)
        {
            Iterator_141450CE0 it(*ppBuckets, ppBuckets, ppEnd);
            if (!it.pNode) it.SkipEmpty();
            return it;
        }
        return Iterator_141450CE0(nullptr, ppEnd, ppEnd);
    }
};

// Calls f on every value in the range.
template <class F> __forceinline void Each_141450CE0(Iterator_141450CE0 it, Iterator_141450CE0 e, F f)
{
    for (; it.pNode > e.pNode; it.Next())
        f(it.pNode->pValue);
}

// A shared object's control block: strong count at +8, weak count at +0xC.
struct Control_141450CE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct SharedPtr_141450CE0
{
    void* pObject;                          // 0x00
    Control_141450CE0* pControl;            // 0x08

    ~SharedPtr_141450CE0()
    {
        Control_141450CE0* p = pControl;
        if (p)
        {
            if (_InterlockedExchangeAdd(&p->nUses, -1) == 1)
            {
                p->Destroy();
                long nOld = _InterlockedExchangeAdd(&p->nWeaks, -1);
                if (nOld - 1 == 0)
                    p->DeleteThis();
            }
        }
    }
};

struct Object_141464E50
{
    Object_141464E50();
    virtual ~Object_141464E50();   // 0x0000000141464EB0

    char pad0x008[0x640 - 0x008];
    Map_141450CE0 tEntries;                         // 0x640
};

struct Object_141450CE0 : Object_141464E50
{
    Object_141450CE0();
    ~Object_141450CE0() override
    {
        b690 = true;
        AcquireSRWLockExclusive(&tLock);
        Each_141450CE0(tEntries.Begin(), tEntries.End(), sub_0000000141479F00);
        ReleaseSRWLockExclusive(&tLock);
    }

    _RTL_SRWLOCK tLock;                             // 0x660
    SharedPtr_141450CE0 tShared;                    // 0x668
    char pad0x678[0x690 - 0x678];
    bool b690;                                      // 0x690
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141450CE0::Object_141450CE0() {}

// Flags the object and every entry under the lock, drops the shared member and destroys the base.
// 0x0000000141450CE0 thunk vdtor:Object_141450CE0
