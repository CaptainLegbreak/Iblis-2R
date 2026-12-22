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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

class RefCount_140097000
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

struct Resource_14091E930
{
    void Release();   // 0x000000014091E930
};

struct SharedPtr_140548190
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08
};
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190

struct Member38_14057E040
{
    SharedPtr_140548190* pData;             // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
    SharedPtr_140548190 aInline[8];         // 0x18

    Member38_14057E040(Member38_14057E040&& t);
};
void sub_000000014057ED20(Member38_14057E040* pThis, Member38_14057E040* pRight);   // 0x000000014057ED20

inline Member38_14057E040::Member38_14057E040(Member38_14057E040&& t)
{
    pData = aInline;
    nCapacity = (long long)0x8000000000000008ull;
    nSize = 0;
    sub_000000014057ED20(this, &t);
}

struct Member20_14057E040
{
    void* pObject;                          // 0x00
    RefCount_140097000* pRep;               // 0x08

    Member20_14057E040(Member20_14057E040&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
};

struct Owned_14057E040
{
    Resource_14091E930* pObject;

    Owned_14057E040(Owned_14057E040&& t) : pObject(t.pObject) { t.pObject = nullptr; }
};

struct Pair_14057E040
{
    long long nFirst;
    long long nSecond;
};

struct Record_14057E040
{
    int nId;                                // 0x00
    Owned_14057E040 tOwned;                 // 0x08
    Pair_14057E040 tPair;                   // 0x10
    Member20_14057E040 tFirst;              // 0x20
    void* pValue;                           // 0x30
    Member38_14057E040 tSecond;             // 0x38

    Record_14057E040(Record_14057E040&& t)
        : nId(t.nId), tOwned(static_cast<Owned_14057E040&&>(t.tOwned)), tPair(t.tPair), tFirst(static_cast<Member20_14057E040&&>(t.tFirst)),
          pValue(t.pValue), tSecond(static_cast<Member38_14057E040&&>(t.tSecond))
    {
    }
    Record_14057E040& operator=(Record_14057E040&& tRight);   // 0x000000014057E040
    ~Record_14057E040()
    {
        sub_0000000140548190(tSecond.pData, tSecond.pData + tSecond.nSize);
        if (tSecond.nCapacity >= 0)
        {
            void* pMemory = tSecond.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            tSecond.pData = nullptr;
        }
        RefCount_140097000* pRep = tFirst.pRep;
        if (pRep)
            pRep->DecrementUses();
        if (tOwned.pObject)
            tOwned.pObject->Release();
    }
};

struct Element_14057DF90
{
    ~Element_14057DF90();   // 0x000000014057DF90
};

struct Owner_14057A2F0
{
    char unk0x00[0x38];
    Record_14057E040* pBegin;               // 0x38
    Record_14057E040* pEnd;                 // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x000000014057A2F0
void Owner_14057A2F0::RemoveAt(unsigned long long nIndex)
{
    Record_14057E040 tLast(static_cast<Record_14057E040&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Record_14057E040&&>(tLast);
    ((Element_14057DF90*)&pEnd[-1])->~Element_14057DF90();
    --pEnd;
}
