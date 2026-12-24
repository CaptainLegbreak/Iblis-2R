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

void sub_00000001408AD340(void* pOwned);   // 0x00000001408AD340
// iblis: differs releases the object passed in rcx; the tree declares it with no parameters

struct SharedPtr_1404D9940;
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940

struct Member20_14050F630;
struct Member38_14050F630;
Member20_14050F630* OwnedPair_14050F400(Member20_14050F630* pThis, Member20_14050F630* pRight);   // 0x00000001400869B0
Member38_14050F630* sub_0000000140510D30(Member38_14050F630* pThis, Member38_14050F630* pRight);   // 0x0000000140510D30
void sub_0000000140510310(Member38_14050F630* pThis, Member38_14050F630* pRight);   // 0x0000000140510310

struct Owned_14050BA60
{
    void* pObject;

    Owned_14050BA60(Owned_14050BA60&& tRight) : pObject(tRight.pObject) { tRight.pObject = nullptr; }
    Owned_14050BA60& operator=(Owned_14050BA60&& tRight)
    {
        if (pObject)
            sub_00000001408AD340(pObject);
        pObject = tRight.pObject;
        tRight.pObject = nullptr;
        return *this;
    }
    ~Owned_14050BA60()
    {
        if (pObject)
            sub_00000001408AD340(pObject);
    }
};

struct Pair_14050BA60
{
    long long nFirst;
    long long nSecond;
};

struct RefCount_14089E520 { virtual void Slot0(); virtual void Slot1(); virtual void Destroy(); virtual void DeleteThis(); long volatile nUses, nWeaks; };
struct Shared_14050BA60
{
    void* pObject;
    RefCount_14089E520* pControl;

    Shared_14050BA60(Shared_14050BA60&& tOther) : pObject(tOther.pObject), pControl(tOther.pControl)
    {
        tOther.pObject = nullptr;
        tOther.pControl = nullptr;
    }
    Shared_14050BA60& operator=(Shared_14050BA60&& tRight)
    {
        OwnedPair_14050F400(reinterpret_cast<Member20_14050F630*>(this), reinterpret_cast<Member20_14050F630*>(&tRight));
        return *this;
    }
    ~Shared_14050BA60()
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

struct Element_14050BA60 { char aData[0x10]; };
struct Array_14050BA60
{
    Element_14050BA60* pData;
    unsigned long long nCount;
    long long nCapacity;
    Element_14050BA60 aStorage[8];

    Array_14050BA60(Array_14050BA60&& tRight)
    {
        nCount = 0;
        pData = aStorage;
        nCapacity = (long long)0x8000000000000008ull;
        sub_0000000140510310(reinterpret_cast<Member38_14050F630*>(this), reinterpret_cast<Member38_14050F630*>(&tRight));
    }
    Array_14050BA60& operator=(Array_14050BA60&& tRight)
    {
        sub_0000000140510D30(reinterpret_cast<Member38_14050F630*>(this), reinterpret_cast<Member38_14050F630*>(&tRight));
        return *this;
    }
    ~Array_14050BA60()
    {
        sub_00000001404D9940((SharedPtr_1404D9940*)pData, (SharedPtr_1404D9940*)(pData + nCount));
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Record_14050BA60
{
    int nId;                                    // 0x00
    Owned_14050BA60 tOwned;                     // 0x08
    Pair_14050BA60 tPair;                       // 0x10
    Shared_14050BA60 tFirst;                    // 0x20
    void* pValue;                               // 0x30
    Array_14050BA60 tSecond;                    // 0x38

    Record_14050BA60(Record_14050BA60&& o)
        : nId(o.nId), tOwned(static_cast<Owned_14050BA60&&>(o.tOwned)), tPair(o.tPair),
          tFirst(static_cast<Shared_14050BA60&&>(o.tFirst)), pValue(o.pValue), tSecond(static_cast<Array_14050BA60&&>(o.tSecond))
    {
    }
    Record_14050BA60& operator=(Record_14050BA60&& tRight)
    {
        nId = tRight.nId;
        tOwned = static_cast<Owned_14050BA60&&>(tRight.tOwned);
        tPair = tRight.tPair;
        tFirst = static_cast<Shared_14050BA60&&>(tRight.tFirst);
        pValue = tRight.pValue;
        tSecond = static_cast<Array_14050BA60&&>(tRight.tSecond);
        return *this;
    }
};
struct Record_14050F630;
Record_14050F630& sub_000000014050F630(Record_14050F630* pThis, Record_14050F630* pRight);   // 0x000000014050F630
// iblis: differs Record_14050F630::operator=, called here on this vector's records

struct Owner_14050BA60
{
    char pad00[0x38];
    Record_14050BA60* pBegin;                   // 0x38
};

// Swaps two records by moving through a temporary.
// 0x000000014050BA60
void sub_000000014050BA60(Owner_14050BA60* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Record_14050BA60* pA = &pThis->pBegin[nFirst];
    Record_14050BA60* pB = &pThis->pBegin[nSecond];
    Record_14050BA60 tTemp(static_cast<Record_14050BA60&&>(*pA));
    sub_000000014050F630((Record_14050F630*)pA, (Record_14050F630*)pB);
    *pB = static_cast<Record_14050BA60&&>(tTemp);
}
