// 0x00000001413B3C10  destroys the elements of [pBegin, pEnd) (0xF0 bytes each) through 0x14139B470
// D2R-only (blz container): the range destroy a vector's clear uses; the allocator argument is not needed.

struct sub_00000001413B3C10_Element
{
    unsigned char aData[0xF0];
};

struct sub_00000001413B3C10_Allocator
{
};

void sub_000000014139B470(sub_00000001413B3C10_Element* pElement);   // 0x000000014139B470

// 0x00000001413B3C10
void sub_00000001413B3C10(sub_00000001413B3C10_Element* pBegin, sub_00000001413B3C10_Element* pEnd, sub_00000001413B3C10_Allocator tAllocator)
{
    for (; pBegin != pEnd; ++pBegin)
    {
        sub_000000014139B470(pBegin);
    }
}
