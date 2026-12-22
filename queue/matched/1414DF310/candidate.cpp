#include "D2R/Allocator.h"
#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000141508540_Object;
void sub_0000000141508540(sub_0000000141508540_Object* pObject);   // 0x0000000141508540

struct Node_1414DF310
{
    Node_1414DF310* pNext;                          // 0x00
    unsigned long long nKey;                        // 0x08
    sub_0000000141508540_Object* pValue;            // 0x10
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table. The game's iterator orders its node
// pointers (> and <=) where equality would do.
struct Iterator_1414DF310
{
    Node_1414DF310* pNode;
    Node_1414DF310** ppBucket;
    Node_1414DF310** ppEnd;
    Iterator_1414DF310(Node_1414DF310* p, Node_1414DF310** a, Node_1414DF310** b) : pNode(p), ppBucket(a), ppEnd(b) {}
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
        if (pNode > (Node_1414DF310*)0)
            pNode = pNode->pNext;
        if (pNode <= (Node_1414DF310*)0)
            SkipEmpty();
    }
};
struct Map_1414DF310
{
    unsigned long long nBucketCount;
    Node_1414DF310** ppBuckets;
    unsigned long long nSize;
    float fMaxLoad;

    Iterator_1414DF310 End()
    {
        Node_1414DF310** ppEnd = ppBuckets + nBucketCount;
        return Iterator_1414DF310(nullptr, ppEnd, ppEnd);
    }
    Iterator_1414DF310 Begin()
    {
        Node_1414DF310** ppEnd = ppBuckets + nBucketCount;
        if (ppBuckets)
        {
            Iterator_1414DF310 it(*ppBuckets, ppBuckets, ppEnd);
            if (!it.pNode) it.SkipEmpty();
            return it;
        }
        return Iterator_1414DF310(nullptr, ppEnd, ppEnd);
    }
};

// Calls f on every value in the range.
template <class F> __forceinline void Each_1414DF310(Iterator_1414DF310 it, Iterator_1414DF310 e, F f)
{
    for (; it.pNode > e.pNode; it.Next())
        f(it.pNode->pValue);
}

// A shared object's control block: strong count at +8, weak count at +0xC.
struct Control_1414DF310
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct SharedPtr_1414DF310
{
    void* pObject;                          // 0x00
    Control_1414DF310* pControl;            // 0x08

    ~SharedPtr_1414DF310()
    {
        Control_1414DF310* p = pControl;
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

struct Object_1414F3480
{
    Object_1414F3480();
    virtual ~Object_1414F3480();   // 0x00000001414F34E0

    char pad0x008[0x640 - 0x008];
    Map_1414DF310 tEntries;                         // 0x640
};

struct Object_1414DF310 : Object_1414F3480
{
    Object_1414DF310();
    ~Object_1414DF310() override
    {
        b690 = true;
        AcquireSRWLockExclusive(&tLock);
        Each_1414DF310(tEntries.Begin(), tEntries.End(), sub_0000000141508540);
        ReleaseSRWLockExclusive(&tLock);
    }

    _RTL_SRWLOCK tLock;                             // 0x660
    SharedPtr_1414DF310 tShared;                    // 0x668
    char pad0x678[0x690 - 0x678];
    bool b690;                                      // 0x690
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1414DF310::Object_1414DF310() {}

// Flags the object and every entry under the lock, drops the shared member and destroys the base.
// 0x00000001414DF310 thunk vdtor:Object_1414DF310
