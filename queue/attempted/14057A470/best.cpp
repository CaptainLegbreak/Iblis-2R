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

void sub_000000014091E930(void* pOwned);   // 0x000000014091E930
// iblis: differs releases the object passed in rcx; the tree declares it with no parameters

struct SharedPtr_140548190;
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190

struct Member20_14057E040;
struct Member38_14057E040;
Member20_14057E040* OwnedPair_14057DE10(Member20_14057E040* pThis, Member20_14057E040* pRight);   // 0x0000000140097000
Member38_14057E040* sub_000000014057F740(Member38_14057E040* pThis, Member38_14057E040* pRight);   // 0x000000014057F740
void sub_000000014057ED20(Member38_14057E040* pThis, Member38_14057E040* pRight);   // 0x000000014057ED20

struct Owned_14057A470
{
    void* pObject;

    Owned_14057A470(Owned_14057A470&& tRight) : pObject(tRight.pObject) { tRight.pObject = nullptr; }
    Owned_14057A470& operator=(Owned_14057A470&& tRight)
    {
        if (pObject)
            sub_000000014091E930(pObject);
        pObject = tRight.pObject;
        tRight.pObject = nullptr;
        return *this;
    }
    ~Owned_14057A470()
    {
        if (pObject)
            sub_000000014091E930(pObject);
    }
};

struct Pair_14057A470
{
    long long nFirst;
    long long nSecond;
};

struct RefCount_14090FB40 { virtual void Slot0(); virtual void Slot1(); virtual void Destroy(); virtual void DeleteThis(); long volatile nUses, nWeaks; };
struct Shared_14057A470
{
    void* pObject;
    RefCount_14090FB40* pControl;

    Shared_14057A470(Shared_14057A470&& tOther) : pObject(tOther.pObject), pControl(tOther.pControl)
    {
        tOther.pObject = nullptr;
        tOther.pControl = nullptr;
    }
    Shared_14057A470& operator=(Shared_14057A470&& tRight)
    {
        OwnedPair_14057DE10(reinterpret_cast<Member20_14057E040*>(this), reinterpret_cast<Member20_14057E040*>(&tRight));
        return *this;
    }
    ~Shared_14057A470()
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

struct Element_14057A470 { char aData[0x10]; };
struct Array_14057A470
{
    Element_14057A470* pData;
    unsigned long long nCount;
    long long nCapacity;
    Element_14057A470 aStorage[8];

    Array_14057A470(Array_14057A470&& tRight)
    {
        nCount = 0;
        pData = aStorage;
        nCapacity = (long long)0x8000000000000008ull;
        sub_000000014057ED20(reinterpret_cast<Member38_14057E040*>(this), reinterpret_cast<Member38_14057E040*>(&tRight));
    }
    Array_14057A470& operator=(Array_14057A470&& tRight)
    {
        sub_000000014057F740(reinterpret_cast<Member38_14057E040*>(this), reinterpret_cast<Member38_14057E040*>(&tRight));
        return *this;
    }
    ~Array_14057A470()
    {
        sub_0000000140548190((SharedPtr_140548190*)pData, (SharedPtr_140548190*)(pData + nCount));
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Record_14057A470
{
    int nId;                                    // 0x00
    Owned_14057A470 tOwned;                     // 0x08
    Pair_14057A470 tPair;                       // 0x10
    Shared_14057A470 tFirst;                    // 0x20
    void* pValue;                               // 0x30
    Array_14057A470 tSecond;                    // 0x38

    Record_14057A470(Record_14057A470&& o)
        : nId(o.nId), tOwned(static_cast<Owned_14057A470&&>(o.tOwned)), tPair(o.tPair),
          tFirst(static_cast<Shared_14057A470&&>(o.tFirst)), pValue(o.pValue), tSecond(static_cast<Array_14057A470&&>(o.tSecond))
    {
    }
    Record_14057A470& operator=(Record_14057A470&& tRight)
    {
        nId = tRight.nId;
        tOwned = static_cast<Owned_14057A470&&>(tRight.tOwned);
        tPair = tRight.tPair;
        tFirst = static_cast<Shared_14057A470&&>(tRight.tFirst);
        pValue = tRight.pValue;
        tSecond = static_cast<Array_14057A470&&>(tRight.tSecond);
        return *this;
    }
};
struct Record_14057E040;
Record_14057E040& sub_000000014057E040(Record_14057E040* pThis, Record_14057E040* pRight);   // 0x000000014057E040
// iblis: differs Record_14057E040::operator=, called here on this vector's records

struct Owner_14057A470
{
    char pad00[0x38];
    Record_14057A470* pBegin;                   // 0x38
};

// Swaps two records by moving through a temporary.
// 0x000000014057A470
void sub_000000014057A470(Owner_14057A470* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Record_14057A470* pA = &pThis->pBegin[nFirst];
    Record_14057A470* pB = &pThis->pBegin[nSecond];
    Record_14057A470 tTemp(static_cast<Record_14057A470&&>(*pA));
    sub_000000014057E040((Record_14057E040*)pA, (Record_14057E040*)pB);
    *pB = static_cast<Record_14057A470&&>(tTemp);
}
