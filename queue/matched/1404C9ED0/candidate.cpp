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

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_1400869B0
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    SharedPtr_1400869B0(SharedPtr_1400869B0&& tOther) : pObject(tOther.pObject), pRefCount(tOther.pRefCount)
    {
        tOther.pObject = nullptr;
        tOther.pRefCount = nullptr;
    }
    ~SharedPtr_1400869B0()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) - 1 == 0)
        {
            pCount->Destroy();
            long n = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (n - 1 == 0)
                pCount->DeleteThis();
        }
    }
};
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

// A string with a 0x9B-character buffer of its own.
struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                       // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    ~String_14025D300()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_140C21930;
void sub_00000001404CB1C0(Object_140C21930* pThis);   // 0x00000001404CB1C0

struct Item_1404C9ED0
{
    String_14025D300 tName;                 // 0x00
    SharedPtr_1400869B0 tShared;             // 0xB8

    Item_1404C9ED0(Item_1404C9ED0&& tOther)
        : tName(static_cast<String_14025D300&&>(tOther.tName)), tShared(static_cast<SharedPtr_1400869B0&&>(tOther.tShared))
    {
    }
    Item_1404C9ED0& operator=(Item_1404C9ED0&& tOther)
    {
        reinterpret_cast<String_14007A040&>(tName).MoveFrom(reinterpret_cast<String_14007A040&>(tOther.tName));
        OwnedPair_14050F400(&tShared, &tOther.tShared);
        return *this;
    }
};

struct Owner_1404C9ED0
{
    char pad00[0x38];
    Item_1404C9ED0* pBegin;                 // 0x38
    Item_1404C9ED0* pEnd;                   // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// Removes item nIndex by moving the last item into its place and dropping the last one.
// 0x00000001404C9ED0
void Owner_1404C9ED0::RemoveAt(unsigned long long nIndex)
{
    Item_1404C9ED0 tLast(static_cast<Item_1404C9ED0&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Item_1404C9ED0&&>(tLast);
    sub_00000001404CB1C0((Object_140C21930*)(pEnd - 1));
    --pEnd;
}
