// Removes the element at an index by moving the last element into its place and dropping the last one.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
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

struct Shared_14050E050
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    int nUnk08;
    long nRefCount;                         // 0x0C
};

struct Inner_1404B0A80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x40];                 // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    ~Inner_1404B0A80()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_14050E0D0;
Object_14050E0D0* sub_000000014050E0D0(Object_14050E0D0* self, Object_14050E0D0* other);   // 0x000000014050E0D0
struct Object_14050E050;
void sub_000000014050E050(Object_14050E050* pThis);   // 0x000000014050E050

struct Entry_140506210
{
    int n00;                                // 0x00
    Inner_1404B0A80 tFirst;                 // 0x08
    int n60;                                // 0x60
    Inner_1404B0A80 tSecond;                // 0x68
    unsigned char nC0;                      // 0xC0
    unsigned char nC1;                      // 0xC1, valid when bC2
    bool bC2;                               // 0xC2
    void* pC8;                              // 0xC8
    Shared_14050E050* pShared;              // 0xD0

    Entry_140506210(Entry_140506210&& t)
        : n00(t.n00), tFirst(static_cast<Inner_1404B0A80&&>(t.tFirst)), n60(t.n60), tSecond(static_cast<Inner_1404B0A80&&>(t.tSecond)), nC0(t.nC0)
    {
        bC2 = t.bC2;
        if (bC2)
            nC1 = t.nC1;
        pC8 = t.pC8;
        pShared = t.pShared;
        t.pShared = nullptr;
    }
    ~Entry_140506210()
    {
        Shared_14050E050* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefCount, -1) == 1)
            p->Release();
        bC2 = false;
    }
};

struct Owner_140506210
{
    char unk0x00[0x38];
    Entry_140506210* pBegin;                // 0x38
    Entry_140506210* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x0000000140506210
void Owner_140506210::RemoveAt(unsigned long long nIndex)
{
    Entry_140506210 tLast(static_cast<Entry_140506210&&>(pEnd[-1]));
    sub_000000014050E0D0((Object_14050E0D0*)&pBegin[nIndex], (Object_14050E0D0*)&tLast);
    sub_000000014050E050((Object_14050E050*)&pEnd[-1]);
    --pEnd;
}
