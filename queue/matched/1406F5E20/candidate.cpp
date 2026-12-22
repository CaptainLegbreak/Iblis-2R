#include <utility>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140088E90;
struct String_1402A5050
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x9B];                 // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    ~String_1402A5050()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct Record_1406F5F60
{
    String_1402A5050 tBase;             // 0x00
    int nB8;                            // 0xB8
    int nBC;                            // 0xBC
    int nC0;                            // 0xC0
    bool bC4;                           // 0xC4
    bool bC5;                           // 0xC5
    bool bC6;                           // 0xC6

    Record_1406F5F60(Record_1406F5F60&& o)
        : tBase(std::move(o.tBase)), nB8(o.nB8), nBC(o.nBC), nC0(o.nC0), bC4(o.bC4), bC5(o.bC5), bC6(o.bC6)
    {
    }
    void Assign(Record_1406F5F60& o)
    {
        reinterpret_cast<String_140088E90&>(tBase).MoveFrom(reinterpret_cast<String_140088E90&>(o.tBase));
        nB8 = o.nB8;
        nBC = o.nBC;
        nC0 = o.nC0;
        bC4 = o.bC4;
        bC5 = o.bC5;
        bC6 = o.bC6;
    }
};
Record_1406F5F60* sub_00000001406F5F60(Record_1406F5F60* pThis, Record_1406F5F60* pOther);   // 0x00000001406F5F60

struct Owner_1406F5E20
{
    char pad00[0x38];
    Record_1406F5F60* pBegin;           // 0x38

    void sub_00000001406F5E20(unsigned long long nFirst, unsigned long long nSecond);
};

inline void Swap(Record_1406F5F60& a, Record_1406F5F60& b)
{
    Record_1406F5F60 tTemp(std::move(a));
    sub_00000001406F5F60(&a, &b);
    b.Assign(tTemp);
}

// Swaps two records.
// 0x00000001406F5E20
void Owner_1406F5E20::sub_00000001406F5E20(unsigned long long nFirst, unsigned long long nSecond)
{
    Swap(pBegin[nFirst], pBegin[nSecond]);
}
