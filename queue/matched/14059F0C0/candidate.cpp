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

// A string with a 128-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1405A24B0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x80];                 // 0x18

    Inner_1405A24B0(Inner_1405A24B0&& tOther);   // 0x00000001404D4A20
    ~Inner_1405A24B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Head_1405A2530
{
    unsigned long long aValues[4];      // 0x00
};

struct Object_1405A2530
{
    Head_1405A2530 tHead;               // 0x00
    void* p20;                          // 0x20
    Inner_1405A24B0 tInner;             // 0x28
    int nC0;                            // 0xC0
    float fC4;                          // 0xC4
    int nC8;                            // 0xC8
    float fCC;                          // 0xCC
    unsigned char bD0;                  // 0xD0

    Object_1405A2530(Object_1405A2530&& o)
        : tHead(o.tHead), p20(o.p20), tInner(std::move(o.tInner)), nC0(o.nC0), fC4(o.fC4), nC8(o.nC8), fCC(o.fCC), bD0(o.bD0)
    {
    }
};
Object_1405A2530* sub_00000001405A2530(Object_1405A2530* pThis, const Object_1405A2530* pOther);   // 0x00000001405A2530

struct Owner_14059F0C0
{
    char pad00[0x38];
    Object_1405A2530* pBegin;           // 0x38
    Object_1405A2530* pEnd;             // 0x40

    void sub_000000014059F0C0(unsigned long long nIndex);
};

// Removes a record by moving the last one into its place.
// 0x000000014059F0C0
void Owner_14059F0C0::sub_000000014059F0C0(unsigned long long nIndex)
{
    Object_1405A2530 tLast(std::move(pEnd[-1]));
    sub_00000001405A2530(pBegin + nIndex, &tLast);
    (pEnd - 1)->~Object_1405A2530();
    --pEnd;
}
