// 0x00000001413BD480  clears a vector of 0x128-byte elements: destroys [begin, begin + count) through 0x141398B40, count = 0
// D2R-only (blz container). The allocator is an empty class passed by value (its byte is never set).

typedef unsigned long long size_t;

struct sub_00000001413BD480_Element
{
    unsigned char aData[0x128];
};

struct sub_00000001413BD480_Allocator
{
};

void sub_0000000141398B40(sub_00000001413BD480_Element* pBegin, sub_00000001413BD480_Element* pEnd, sub_00000001413BD480_Allocator tAllocator);   // 0x0000000141398B40

struct sub_00000001413BD480_Vector
{
    sub_00000001413BD480_Element* pData;                      // +0x00
    size_t nSize;                                      // +0x08

    void sub_00000001413BD480();
};

// 0x00000001413BD480
void sub_00000001413BD480_Vector::sub_00000001413BD480()
{
    sub_00000001413BD480_Allocator tAllocator;
    sub_0000000141398B40(pData, pData + nSize, tAllocator);
    nSize = 0;
}
