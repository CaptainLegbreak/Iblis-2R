// 0x00000001413C1F90  destroys the elements of [pBegin, pEnd) (0xD28 bytes each) through 0x1413C4040
// D2R-only (blz container): the range destroy a vector's clear uses; the allocator argument is not needed.

struct sub_00000001413C1F90_Element
{
    unsigned char aData[0xD28];
};

struct sub_00000001413C1F90_Allocator
{
};

void sub_00000001413C4040(sub_00000001413C1F90_Element* pElement);   // 0x00000001413C4040

// 0x00000001413C1F90
void sub_00000001413C1F90(sub_00000001413C1F90_Element* pBegin, sub_00000001413C1F90_Element* pEnd, sub_00000001413C1F90_Allocator tAllocator)
{
    for (; pBegin != pEnd; ++pBegin)
    {
        sub_00000001413C4040(pBegin);
    }
}
