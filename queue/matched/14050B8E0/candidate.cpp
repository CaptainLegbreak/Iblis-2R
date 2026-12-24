// Removes the record at an index by moving the last record into its place and dropping the last one.
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

class RefCount_1400869B0
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    void DecrementWeaks()
    {
        long nCount = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nCount - 1 == 0)
            DeleteThis();
    }

    void DecrementUses()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            DecrementWeaks();
        }
    }
};

struct Resource_1408AD340
{
    void Release();   // 0x00000001408AD340
};

struct SharedPtr_1404D9940
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08
};
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940

struct Member38_14050F630
{
    SharedPtr_1404D9940* pData;             // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
    SharedPtr_1404D9940 aInline[8];         // 0x18

    Member38_14050F630(Member38_14050F630&& t);
};
void sub_0000000140510310(Member38_14050F630* pThis, Member38_14050F630* pRight);   // 0x0000000140510310

inline Member38_14050F630::Member38_14050F630(Member38_14050F630&& t)
{
    pData = aInline;
    nCapacity = (long long)0x8000000000000008ull;
    nSize = 0;
    sub_0000000140510310(this, &t);
}

struct Member20_14050F630
{
    void* pObject;                          // 0x00
    RefCount_1400869B0* pRep;               // 0x08

    Member20_14050F630(Member20_14050F630&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
};

struct Owned_14050F630
{
    Resource_1408AD340* pObject;

    Owned_14050F630(Owned_14050F630&& t) : pObject(t.pObject) { t.pObject = nullptr; }
};

struct Pair_14050F630
{
    long long nFirst;
    long long nSecond;
};

struct Record_14050F630
{
    int nId;                                // 0x00
    Owned_14050F630 tOwned;                 // 0x08
    Pair_14050F630 tPair;                   // 0x10
    Member20_14050F630 tFirst;              // 0x20
    void* pValue;                           // 0x30
    Member38_14050F630 tSecond;             // 0x38

    Record_14050F630(Record_14050F630&& t)
        : nId(t.nId), tOwned(static_cast<Owned_14050F630&&>(t.tOwned)), tPair(t.tPair), tFirst(static_cast<Member20_14050F630&&>(t.tFirst)),
          pValue(t.pValue), tSecond(static_cast<Member38_14050F630&&>(t.tSecond))
    {
    }
    Record_14050F630& operator=(Record_14050F630&& tRight);   // 0x000000014050F630
    ~Record_14050F630()
    {
        sub_00000001404D9940(tSecond.pData, tSecond.pData + tSecond.nSize);
        if (tSecond.nCapacity >= 0)
        {
            void* pMemory = tSecond.pData;
            sub_0000000140B3AC60()->Free(pMemory);
            tSecond.pData = nullptr;
        }
        RefCount_1400869B0* pRep = tFirst.pRep;
        if (pRep)
            pRep->DecrementUses();
        if (tOwned.pObject)
            tOwned.pObject->Release();
    }
};

struct Element_14050F580
{
    ~Element_14050F580();   // 0x000000014050F580
};

struct Owner_14050B8E0
{
    char unk0x00[0x38];
    Record_14050F630* pBegin;               // 0x38
    Record_14050F630* pEnd;                 // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x000000014050B8E0
void Owner_14050B8E0::RemoveAt(unsigned long long nIndex)
{
    Record_14050F630 tLast(static_cast<Record_14050F630&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Record_14050F630&&>(tLast);
    ((Element_14050F580*)&pEnd[-1])->~Element_14050F580();
    --pEnd;
}
