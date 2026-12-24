// Forwards copies of the two values to 0x140FEFCC0 with a descriptor taken from the source, its width defaulting to 12 when unset.
struct Descriptor_0000000140F4B6B0
{
    void* pData;
    int nFirst;
    int nWidth;

    Descriptor_0000000140F4B6B0() {}
};

struct Value_0000000140F4B6B0
{
    float fX, fY, fZ, fW;

    Value_0000000140F4B6B0() {}
};

void sub_0000000140FEFCC0(Descriptor_0000000140F4B6B0* pDescriptor, Value_0000000140F4B6B0* pFirst, Value_0000000140F4B6B0* pSecond);   // 0x0000000140FEFCC0

// 0x0000000140F4B6B0
void sub_0000000140F4B6B0(const Descriptor_0000000140F4B6B0* pSource, const Value_0000000140F4B6B0* pFirst, const Value_0000000140F4B6B0* pSecond)
{
    int nWidth = pSource->nWidth ? pSource->nWidth : 12;
    Descriptor_0000000140F4B6B0 tDescriptor;
    tDescriptor.pData = pSource->pData;
    tDescriptor.nFirst = pSource->nFirst;
    tDescriptor.nWidth = nWidth;
    Value_0000000140F4B6B0 tFirst = *pFirst;
    Value_0000000140F4B6B0 tSecond = *pSecond;
    sub_0000000140FEFCC0(&tDescriptor, &tFirst, &tSecond);
}
