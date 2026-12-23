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

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_140097000
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    SharedPtr_140097000(SharedPtr_140097000&& tOther) : pObject(tOther.pObject), pRefCount(tOther.pRefCount)
    {
        tOther.pObject = nullptr;
        tOther.pRefCount = nullptr;
    }
    ~SharedPtr_140097000()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) - 1 == 0)
        {
            pCount->Destroy();
            long n = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (n - 1 == 0)
                pCount->DeleteThis();
        }
    }
};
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

// A string with a 0x9B-character buffer of its own.
struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                       // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    ~String_1402A5050()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_140C9D400;
void sub_0000000140539A60(Object_140C9D400* pThis);   // 0x0000000140539A60

struct Item_140538770
{
    String_1402A5050 tName;                 // 0x00
    SharedPtr_140097000 tShared;             // 0xB8

    Item_140538770(Item_140538770&& tOther)
        : tName(static_cast<String_1402A5050&&>(tOther.tName)), tShared(static_cast<SharedPtr_140097000&&>(tOther.tShared))
    {
    }
    Item_140538770& operator=(Item_140538770&& tOther)
    {
        reinterpret_cast<String_140088E90&>(tName).MoveFrom(reinterpret_cast<String_140088E90&>(tOther.tName));
        OwnedPair_14057DE10(&tShared, &tOther.tShared);
        return *this;
    }
};

struct Owner_140538770
{
    char pad00[0x38];
    Item_140538770* pBegin;                 // 0x38
    Item_140538770* pEnd;                   // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// Removes item nIndex by moving the last item into its place and dropping the last one.
// 0x0000000140538770
void Owner_140538770::RemoveAt(unsigned long long nIndex)
{
    Item_140538770 tLast(static_cast<Item_140538770&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Item_140538770&&>(tLast);
    sub_0000000140539A60((Object_140C9D400*)(pEnd - 1));
    --pEnd;
}
