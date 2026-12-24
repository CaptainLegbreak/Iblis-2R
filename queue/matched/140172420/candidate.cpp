// Removes the element at an index by moving the last element into its place and dropping the last one.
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

struct Object_0000000140172AC0;
void sub_0000000140172AC0(Object_0000000140172AC0* pThis);   // 0x0000000140172AC0

struct Text_140172420
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
    char aBuffer[0x30];                     // 0x18
};

struct Pair_140172420
{
    float x;
    float y;
};

struct Entry_140172420
{
    SharedPtr_1400869B0 tShared;            // 0x00
    int n10;                                // 0x10
    long long n18;                          // 0x18
    int n20;                                // 0x20
    Text_140172420 tText;                   // 0x28
    Pair_140172420 tPair;                   // 0x70
    unsigned char n78;                      // 0x78

    Entry_140172420(Entry_140172420&& t)
    {
        tShared.pObject = t.tShared.pObject;
        tShared.pRep = t.tShared.pRep;
        t.tShared.pObject = nullptr;
        t.tShared.pRep = nullptr;
        n10 = t.n10;
        n18 = t.n18;
        n20 = t.n20;
        sub_0000000140172BD0((String_1400357E0*)&tText, (String_1400357E0*)&t.tText);
        tPair.x = t.tPair.x;
        tPair.y = t.tPair.y;
        n78 = t.n78;
    }
    Entry_140172420& operator=(Entry_140172420&& t)
    {
        ((Member20_14050F630*)OwnedPair_14050F400((SharedPtr_1400869B0*)((Member20_14050F630*)&tShared), (SharedPtr_1400869B0*)((Member20_14050F630*)&t.tShared)));
        n10 = t.n10;
        n18 = t.n18;
        n20 = t.n20;
        ((String_14007A040*)&tText)->MoveFrom(*(String_14007A040*)&t.tText);
        tPair = t.tPair;
        n78 = t.n78;
        return *this;
    }
    ~Entry_140172420()
    {
        if (tText.nCapacity >= 0)
        {
            char* pMemory = tText.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        RefCount_1400869B0* pRep = tShared.pRep;
        if (pRep)
            pRep->DecrementUses();
    }
};

struct Owner_140172420
{
    char unk0x00[0x38];
    Entry_140172420* pBegin;                // 0x38
    Entry_140172420* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x0000000140172420
void Owner_140172420::RemoveAt(unsigned long long nIndex)
{
    Entry_140172420 tLast(static_cast<Entry_140172420&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Entry_140172420&&>(tLast);
    sub_0000000140172AC0((Object_0000000140172AC0*)&pEnd[-1]);
    --pEnd;
}
