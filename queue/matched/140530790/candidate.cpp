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

// A string with a 128-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_140533B80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x80];                 // 0x18

    Inner_140533B80(Inner_140533B80&& tOther);   // 0x0000000140488300
    ~Inner_140533B80()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Head_140533C00
{
    unsigned long long aValues[4];      // 0x00
};

struct Object_140533C00
{
    Head_140533C00 tHead;               // 0x00
    void* p20;                          // 0x20
    Inner_140533B80 tInner;             // 0x28
    int nC0;                            // 0xC0
    float fC4;                          // 0xC4
    int nC8;                            // 0xC8
    float fCC;                          // 0xCC
    unsigned char bD0;                  // 0xD0

    Object_140533C00(Object_140533C00&& o)
        : tHead(o.tHead), p20(o.p20), tInner(std::move(o.tInner)), nC0(o.nC0), fC4(o.fC4), nC8(o.nC8), fCC(o.fCC), bD0(o.bD0)
    {
    }
};
Object_140533C00* sub_0000000140533C00(Object_140533C00* pThis, const Object_140533C00* pOther);   // 0x0000000140533C00

struct Owner_140530790
{
    char pad00[0x38];
    Object_140533C00* pBegin;           // 0x38
    Object_140533C00* pEnd;             // 0x40

    void sub_0000000140530790(unsigned long long nIndex);
};

// Removes a record by moving the last one into its place.
// 0x0000000140530790
void Owner_140530790::sub_0000000140530790(unsigned long long nIndex)
{
    Object_140533C00 tLast(std::move(pEnd[-1]));
    sub_0000000140533C00(pBegin + nIndex, &tLast);
    (pEnd - 1)->~Object_140533C00();
    --pEnd;
}
