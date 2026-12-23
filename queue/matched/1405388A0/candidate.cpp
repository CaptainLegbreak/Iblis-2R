#include <intrin.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct SharedPtr_140097000;
SharedPtr_140097000* OwnedPair_14057DE10(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10, negative: the text is in aBuffer
    char aBuffer[0x9B];                         // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    String_1402A5050& operator=(String_1402A5050& tRight)
    {
        reinterpret_cast<String_140088E90*>(this)->MoveFrom(reinterpret_cast<String_140088E90&>(tRight));
        return *this;
    }
    ~String_1402A5050()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct RefCount_14090FB40 { virtual void Slot0(); virtual void Slot1(); virtual void Destroy(); virtual void DeleteThis(); long volatile nUses, nWeaks; };
struct Shared_1405388A0
{
    void* pObject;
    RefCount_14090FB40* pControl;

    Shared_1405388A0(Shared_1405388A0&& tOther) : pObject(tOther.pObject), pControl(tOther.pControl)
    {
        tOther.pObject = nullptr;
        tOther.pControl = nullptr;
    }
    Shared_1405388A0& operator=(Shared_1405388A0& tRight)
    {
        OwnedPair_14057DE10(reinterpret_cast<SharedPtr_140097000*>(this), reinterpret_cast<SharedPtr_140097000*>(&tRight));
        return *this;
    }
    ~Shared_1405388A0()
    {
        RefCount_14090FB40* p = pControl;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            long n = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (n - 1 == 0)
                p->DeleteThis();
        }
    }
};

struct Entry_1405388A0
{
    String_1402A5050 tName;                 // 0x00
    Shared_1405388A0 tShared;               // 0xB8
};

struct Owner_1405388A0
{
    char aUnk00[0x38];
    Entry_1405388A0* pFirst;                // 0x38
};

// Swaps two entries (a name string and a shared pointer) of the vector by moving through a temporary.
// 0x00000001405388A0
void sub_00000001405388A0(Owner_1405388A0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_1405388A0* pA = &pThis->pFirst[nFirst];
    Entry_1405388A0* pB = &pThis->pFirst[nSecond];
    Entry_1405388A0 tTemp = { static_cast<String_1402A5050&&>(pA->tName), static_cast<Shared_1405388A0&&>(pA->tShared) };
    pA->tName = pB->tName;
    pA->tShared = pB->tShared;
    pB->tName = tTemp.tName;
    pB->tShared = tTemp.tShared;
}
