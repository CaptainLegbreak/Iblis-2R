// 0x00000001415322B0  clears a vector of 0x80-byte elements: destroys [begin, begin + count) through 0x1413A64B0, count = 0
// D2R-only (blz container). The allocator is an empty class passed by value (its byte is never set).

typedef unsigned long long size_t;

struct sub_00000001415322B0_Element
{
    unsigned char aData[0x80];
};

struct sub_00000001415322B0_Allocator
{
};

void sub_00000001413A64B0(sub_00000001415322B0_Element* pBegin, sub_00000001415322B0_Element* pEnd, sub_00000001415322B0_Allocator tAllocator);   // 0x00000001413A64B0

struct sub_00000001415322B0_Vector
{
    sub_00000001415322B0_Element* pData;                      // +0x00
    size_t nSize;                                      // +0x08

    void sub_00000001415322B0();
};

// 0x00000001415322B0
void sub_00000001415322B0_Vector::sub_00000001415322B0()
{
    sub_00000001415322B0_Allocator tAllocator;
    sub_00000001413A64B0(pData, pData + nSize, tAllocator);
    nSize = 0;
}
