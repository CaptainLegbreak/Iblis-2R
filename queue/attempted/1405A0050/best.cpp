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
Pools* sub_00000001407C14D0();   // 0x00000001407C14D0
struct SharedPointer_14057E510;
SharedPointer_14057E510* sub_000000014057E510(SharedPointer_14057E510* pThis, SharedPointer_14057E510* pOther);   // 0x000000014057E510
struct Owner_1405A2720;
void sub_00000001405A2720(Owner_1405A2720* pThis);   // 0x00000001405A2720

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

// A shared pointer: the object and its reference count (moved by 0x140097000).
struct Member20_14057E040
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Member20_14057E040(Member20_14057E040&& tOther)
    {
        pObject = tOther.pObject;
        tOther.pObject = nullptr;
        pRefCount = tOther.pRefCount;
        tOther.pRefCount = nullptr;
    }
    __forceinline ~Member20_14057E040()
    {
        if (pRefCount)
        {
            if (_InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
            {
                RefCount_0000000140847080* pCount = pRefCount;
                pCount->Destroy();
                long nCount = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nCount - 1 == 0)
                    pRefCount->DeleteThis();
            }
        }
    }
};
Member20_14057E040* OwnedPair_14057DE10(Member20_14057E040* pThis, Member20_14057E040* pRight);   // 0x0000000140097000

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Block_1405A0050
{
    long long a0;
    long long a8;

    Block_1405A0050(const Block_1405A0050& o) { memcpy(this, &o, sizeof(*this)); }
    Block_1405A0050& operator=(const Block_1405A0050& o) { memcpy(this, &o, sizeof(*this)); return *this; }
};

struct Entry_1405A0050
{
    Block_1405A0050 tBlock;                 // 0x00
    int n10;                                // 0x10
    long long n18;                          // 0x18
    Member20_14057E040 tShared;             // 0x20
    SharedObject* pObject;                  // 0x30

    Entry_1405A0050(Entry_1405A0050&& t)
        : tBlock(t.tBlock), n10(t.n10), n18(t.n18), tShared(static_cast<Member20_14057E040&&>(t.tShared))
    {
        pObject = t.pObject;
        t.pObject = nullptr;
    }
    Entry_1405A0050& operator=(Entry_1405A0050&& t)
    {
        tBlock = t.tBlock;
        n10 = t.n10;
        n18 = t.n18;
        OwnedPair_14057DE10(&tShared, &t.tShared);
        sub_000000014057E510((SharedPointer_14057E510*)&pObject, (SharedPointer_14057E510*)&t.pObject);
        return *this;
    }
    __forceinline ~Entry_1405A0050()
    {
        if (pObject && _InterlockedExchangeAdd16(&pObject->nRefs, -1) == 1)
        {
            SharedObject* p = pObject;
            p->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(p);
        }
    }
};

struct Owner_1405A0050
{
    char pad00[0x38];
    Entry_1405A0050* pBegin;                // 0x38
    Entry_1405A0050* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// Removes item nIndex by moving the last item into its place and dropping the last one.
// 0x00000001405A0050
void Owner_1405A0050::RemoveAt(unsigned long long nIndex)
{
    Entry_1405A0050 tLast(static_cast<Entry_1405A0050&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Entry_1405A0050&&>(tLast);
    sub_00000001405A2720((Owner_1405A2720*)&pEnd[-1]);
    --pEnd;
}
