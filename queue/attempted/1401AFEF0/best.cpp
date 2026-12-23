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

struct SharedPtr_140097000
{
    void* pObject;                          // 0x00
    RefCount_140097000* pRep;               // 0x08
};
struct Member20_14057E040;
SharedPtr_140097000* OwnedPair_14057DE10(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct String_140035890;
String_140035890* sub_00000001401B0520(String_140035890* pTo, String_140035890* pFrom);   // 0x00000001401B0520

struct SharedHolder_1401AFEF0 : SharedPtr_140097000
{
    SharedHolder_1401AFEF0(SharedHolder_1401AFEF0&& t)
    {
        pObject = t.pObject;
        pRep = t.pRep;
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
    SharedHolder_1401AFEF0& operator=(SharedHolder_1401AFEF0&& t)
    {
        OwnedPair_14057DE10(this, &t);
        return *this;
    }
    ~SharedHolder_1401AFEF0()
    {
        RefCount_140097000* pRepHeld = pRep;
        if (pRepHeld)
            pRepHeld->DecrementUses();
    }
};

struct Text_1401AFEF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
    char aBuffer[0x30];                     // 0x18

    Text_1401AFEF0(Text_1401AFEF0&& t)
    {
        sub_00000001401B0520((String_140035890*)this, (String_140035890*)&t);
    }
    Text_1401AFEF0& operator=(Text_1401AFEF0&& t)
    {
        ((String_140088E90*)this)->MoveFrom(*(String_140088E90*)&t);
        return *this;
    }
    ~Text_1401AFEF0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Pair_1401AFEF0
{
    float x;
    float y;
};

struct Entry_1401AFEF0
{
    SharedHolder_1401AFEF0 tShared;         // 0x00
    int n10;                                // 0x10
    long long n18;                          // 0x18
    int n20;                                // 0x20
    Text_1401AFEF0 tText;                   // 0x28
    Pair_1401AFEF0 tPair;                   // 0x70
    bool b78;                               // 0x78
};

struct Owner_1401AFEF0
{
    char unk0x00[0x38];
    Entry_1401AFEF0* pBegin;                // 0x38
    Entry_1401AFEF0* pEnd;                  // 0x40

    void Swap(unsigned long long nFirst, unsigned long long nSecond);
};

// 0x00000001401AFEF0
void Owner_1401AFEF0::Swap(unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_1401AFEF0& tFirst = pBegin[nFirst];
    Entry_1401AFEF0& tSecond = pBegin[nSecond];
    Entry_1401AFEF0 tKept(static_cast<Entry_1401AFEF0&&>(tFirst));
    tFirst = static_cast<Entry_1401AFEF0&&>(tSecond);
    tSecond = static_cast<Entry_1401AFEF0&&>(tKept);
}
