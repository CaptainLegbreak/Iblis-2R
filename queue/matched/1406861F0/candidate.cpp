#include <utility>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14007A040;
struct String_14025D300
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x9B];                 // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    ~String_14025D300()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Record_140686330
{
    String_14025D300 tBase;             // 0x00
    int nB8;                            // 0xB8
    int nBC;                            // 0xBC
    int nC0;                            // 0xC0
    bool bC4;                           // 0xC4
    bool bC5;                           // 0xC5
    bool bC6;                           // 0xC6

    Record_140686330(Record_140686330&& o)
        : tBase(std::move(o.tBase)), nB8(o.nB8), nBC(o.nBC), nC0(o.nC0), bC4(o.bC4), bC5(o.bC5), bC6(o.bC6)
    {
    }
    void Assign(Record_140686330& o)
    {
        reinterpret_cast<String_14007A040&>(tBase).MoveFrom(reinterpret_cast<String_14007A040&>(o.tBase));
        nB8 = o.nB8;
        nBC = o.nBC;
        nC0 = o.nC0;
        bC4 = o.bC4;
        bC5 = o.bC5;
        bC6 = o.bC6;
    }
};
Record_140686330* sub_0000000140686330(Record_140686330* pThis, Record_140686330* pOther);   // 0x0000000140686330

struct Owner_1406861F0
{
    char pad00[0x38];
    Record_140686330* pBegin;           // 0x38

    void sub_00000001406861F0(unsigned long long nFirst, unsigned long long nSecond);
};

inline void Swap(Record_140686330& a, Record_140686330& b)
{
    Record_140686330 tTemp(std::move(a));
    sub_0000000140686330(&a, &b);
    b.Assign(tTemp);
}

// Swaps two records.
// 0x00000001406861F0
void Owner_1406861F0::sub_00000001406861F0(unsigned long long nFirst, unsigned long long nSecond)
{
    Swap(pBegin[nFirst], pBegin[nSecond]);
}
