// Swaps two elements by moving them through a local one.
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

struct SharedPtr_1400869B0
{
    void* pObject;                          // 0x00
    RefCount_1400869B0* pRep;               // 0x08
};
struct Member20_14050F630;
SharedPtr_1400869B0* OwnedPair_14050F400(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct String_1400357E0;
String_1400357E0* sub_0000000140172BD0(String_1400357E0* pTo, String_1400357E0* pFrom);   // 0x0000000140172BD0

struct SharedHolder_1401725A0 : SharedPtr_1400869B0
{
    SharedHolder_1401725A0(SharedHolder_1401725A0&& t)
    {
        pObject = t.pObject;
        pRep = t.pRep;
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
    SharedHolder_1401725A0& operator=(SharedHolder_1401725A0&& t)
    {
        OwnedPair_14050F400(this, &t);
        return *this;
    }
    ~SharedHolder_1401725A0()
    {
        RefCount_1400869B0* pRepHeld = pRep;
        if (pRepHeld)
            pRepHeld->DecrementUses();
    }
};

struct Text_1401725A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
    char aBuffer[0x30];                     // 0x18

    Text_1401725A0(Text_1401725A0&& t)
    {
        sub_0000000140172BD0((String_1400357E0*)this, (String_1400357E0*)&t);
    }
    Text_1401725A0& operator=(Text_1401725A0&& t)
    {
        ((String_14007A040*)this)->MoveFrom(*(String_14007A040*)&t);
        return *this;
    }
    ~Text_1401725A0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Pair_1401725A0
{
    float x;
    float y;
};

struct Entry_1401725A0
{
    SharedHolder_1401725A0 tShared;         // 0x00
    int n10;                                // 0x10
    long long n18;                          // 0x18
    int n20;                                // 0x20
    Text_1401725A0 tText;                   // 0x28
    Pair_1401725A0 tPair;                   // 0x70
    bool b78;                               // 0x78
};

struct Owner_1401725A0
{
    char unk0x00[0x38];
    Entry_1401725A0* pBegin;                // 0x38
    Entry_1401725A0* pEnd;                  // 0x40

    void Swap(unsigned long long nFirst, unsigned long long nSecond);
};

// 0x00000001401725A0
void Owner_1401725A0::Swap(unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_1401725A0& tFirst = pBegin[nFirst];
    Entry_1401725A0& tSecond = pBegin[nSecond];
    Entry_1401725A0 tKept(static_cast<Entry_1401725A0&&>(tFirst));
    tFirst = static_cast<Entry_1401725A0&&>(tSecond);
    tSecond = static_cast<Entry_1401725A0&&>(tKept);
}
