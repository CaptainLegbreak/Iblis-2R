#include <intrin.h>

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
    char pad08[0x20];
    short volatile nRefs;          // +0x28
};
struct PoolAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Pools
{
    char pad000[0x1A8];
    PoolAllocator tAllocator;      // +0x1A8
};
Pools* sub_0000000140750C80();   // 0x0000000140750C80
struct SharedPointer_14050FB00;
// noalias (non-original): link-time code generation knew that it keeps neither pointer
__declspec(noalias) SharedPointer_14050FB00* sub_000000014050FB00(SharedPointer_14050FB00* pThis, SharedPointer_14050FB00* pOther);   // 0x000000014050FB00
struct Owner_140533DF0;
void sub_0000000140533DF0(Owner_140533DF0* pThis);   // 0x0000000140533DF0

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

// A shared pointer: the object and its reference count (moved by 0x1400869B0).
struct Member20_14050F630
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Member20_14050F630(Member20_14050F630&& tOther)
    {
        pObject = tOther.pObject;
        pRefCount = tOther.pRefCount;
        tOther.pObject = nullptr;
        tOther.pRefCount = nullptr;
    }
    __forceinline ~Member20_14050F630()
    {
        if (pRefCount)
        {
            if (_InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
            {
                RefCount_00000001407D5F40* pCount = pRefCount;
                pCount->Destroy();
                long nCount = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nCount - 1 == 0)
                    pRefCount->DeleteThis();
            }
        }
    }
};
// noalias (non-original): link-time code generation knew that it keeps neither pointer
struct SharedPtr_1400869B0;
__declspec(noalias) SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pRight);   // 0x00000001400869B0

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Block_140531720
{
    long long a0;
    long long a8;

    Block_140531720(const Block_140531720& o) { memcpy(this, &o, sizeof(*this)); }
    Block_140531720& operator=(const Block_140531720& o) { memcpy(this, &o, sizeof(*this)); return *this; }
};

struct Entry_140531720
{
    Block_140531720 tBlock;                 // 0x00
    // the two copied one by one, as a small class with its own copy functions
    struct Pair { int n10; long long n18; Pair(const Pair& o) : n10(o.n10), n18(o.n18) {} Pair& operator=(const Pair& o) { n10 = o.n10; n18 = o.n18; return *this; } } tPair;   // 0x10
    Member20_14050F630 tShared;             // 0x20
    SharedObject* pObject;                  // 0x30

    Entry_140531720(Entry_140531720&& t)
        : tBlock(t.tBlock), tPair(t.tPair), tShared(static_cast<Member20_14050F630&&>(t.tShared))
    {
        pObject = t.pObject;
        t.pObject = nullptr;
    }
    Entry_140531720& operator=(Entry_140531720&& t)
    {
        tBlock = t.tBlock;
        tPair = t.tPair;
        sub_00000001400869B0((SharedPtr_1400869B0*)&tShared, (SharedPtr_1400869B0*)&t.tShared);
        sub_000000014050FB00((SharedPointer_14050FB00*)&pObject, (SharedPointer_14050FB00*)&t.pObject);
        return *this;
    }
    __forceinline ~Entry_140531720()
    {
        if (pObject && _InterlockedExchangeAdd16(&pObject->nRefs, -1) == 1)
        {
            SharedObject* p = pObject;
            p->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(p);
        }
    }
};

struct Owner_140531720
{
    char pad00[0x38];
    Entry_140531720* pBegin;                // 0x38
    Entry_140531720* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// Removes item nIndex by moving the last item into its place and dropping the last one.
// 0x0000000140531720
void Owner_140531720::RemoveAt(unsigned long long nIndex)
{
    Entry_140531720 tLast(static_cast<Entry_140531720&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Entry_140531720&&>(tLast);
    sub_0000000140533DF0((Owner_140533DF0*)&pEnd[-1]);
    --pEnd;
}
