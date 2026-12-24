#include <intrin.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct SharedPtr_1400869B0;
SharedPtr_1400869B0* OwnedPair_14050F400(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10, negative: the text is in aBuffer
    char aBuffer[0x9B];                         // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    String_14025D300& operator=(String_14025D300& tRight)
    {
        reinterpret_cast<String_14007A040*>(this)->MoveFrom(reinterpret_cast<String_14007A040&>(tRight));
        return *this;
    }
    ~String_14025D300()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct RefCount_14089E520 { virtual void Slot0(); virtual void Slot1(); virtual void Destroy(); virtual void DeleteThis(); long volatile nUses, nWeaks; };
struct Shared_1404CA000
{
    void* pObject;
    RefCount_14089E520* pControl;

    Shared_1404CA000(Shared_1404CA000&& tOther) : pObject(tOther.pObject), pControl(tOther.pControl)
    {
        tOther.pObject = nullptr;
        tOther.pControl = nullptr;
    }
    Shared_1404CA000& operator=(Shared_1404CA000& tRight)
    {
        OwnedPair_14050F400(reinterpret_cast<SharedPtr_1400869B0*>(this), reinterpret_cast<SharedPtr_1400869B0*>(&tRight));
        return *this;
    }
    ~Shared_1404CA000()
    {
        RefCount_14089E520* p = pControl;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            long n = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (n - 1 == 0)
                p->DeleteThis();
        }
    }
};

struct Entry_1404CA000
{
    String_14025D300 tName;                 // 0x00
    Shared_1404CA000 tShared;               // 0xB8
};

struct Owner_1404CA000
{
    char aUnk00[0x38];
    Entry_1404CA000* pFirst;                // 0x38
};

// Swaps two entries (a name string and a shared pointer) of the vector by moving through a temporary.
// 0x00000001404CA000
void sub_00000001404CA000(Owner_1404CA000* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_1404CA000* pA = &pThis->pFirst[nFirst];
    Entry_1404CA000* pB = &pThis->pFirst[nSecond];
    Entry_1404CA000 tTemp = { static_cast<String_14025D300&&>(pA->tName), static_cast<Shared_1404CA000&&>(pA->tShared) };
    pA->tName = pB->tName;
    pA->tShared = pB->tShared;
    pB->tName = tTemp.tName;
    pB->tShared = tTemp.tShared;
}
