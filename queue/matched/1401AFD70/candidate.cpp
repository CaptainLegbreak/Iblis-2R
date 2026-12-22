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

struct Object_00000001401B0410;
void sub_00000001401B0410(Object_00000001401B0410* pThis);   // 0x00000001401B0410

struct Text_1401AFD70
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
    char aBuffer[0x30];                     // 0x18
};

struct Pair_1401AFD70
{
    float x;
    float y;
};

struct Entry_1401AFD70
{
    SharedPtr_140097000 tShared;            // 0x00
    int n10;                                // 0x10
    long long n18;                          // 0x18
    int n20;                                // 0x20
    Text_1401AFD70 tText;                   // 0x28
    Pair_1401AFD70 tPair;                   // 0x70
    unsigned char n78;                      // 0x78

    Entry_1401AFD70(Entry_1401AFD70&& t)
    {
        tShared.pObject = t.tShared.pObject;
        tShared.pRep = t.tShared.pRep;
        t.tShared.pObject = nullptr;
        t.tShared.pRep = nullptr;
        n10 = t.n10;
        n18 = t.n18;
        n20 = t.n20;
        sub_00000001401B0520((String_140035890*)&tText, (String_140035890*)&t.tText);
        tPair.x = t.tPair.x;
        tPair.y = t.tPair.y;
        n78 = t.n78;
    }
    Entry_1401AFD70& operator=(Entry_1401AFD70&& t)
    {
        ((Member20_14057E040*)OwnedPair_14057DE10((SharedPtr_140097000*)((Member20_14057E040*)&tShared), (SharedPtr_140097000*)((Member20_14057E040*)&t.tShared)));
        n10 = t.n10;
        n18 = t.n18;
        n20 = t.n20;
        ((String_140088E90*)&tText)->MoveFrom(*(String_140088E90*)&t.tText);
        tPair = t.tPair;
        n78 = t.n78;
        return *this;
    }
    ~Entry_1401AFD70()
    {
        if (tText.nCapacity >= 0)
        {
            char* pMemory = tText.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        RefCount_140097000* pRep = tShared.pRep;
        if (pRep)
            pRep->DecrementUses();
    }
};

struct Owner_1401AFD70
{
    char unk0x00[0x38];
    Entry_1401AFD70* pBegin;                // 0x38
    Entry_1401AFD70* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x00000001401AFD70
void Owner_1401AFD70::RemoveAt(unsigned long long nIndex)
{
    Entry_1401AFD70 tLast(static_cast<Entry_1401AFD70&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Entry_1401AFD70&&>(tLast);
    sub_00000001401B0410((Object_00000001401B0410*)&pEnd[-1]);
    --pEnd;
}
