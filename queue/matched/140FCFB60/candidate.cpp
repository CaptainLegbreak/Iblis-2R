// Forwards copies of the two values to 0x14105E540 with a descriptor taken from the source, its width defaulting to 12 when unset.
struct Descriptor_0000000140FCFB60
{
    void* pData;
    int nFirst;
    int nWidth;

    Descriptor_0000000140FCFB60() {}
};

struct Value_0000000140FCFB60
{
    float fX, fY, fZ, fW;

    Value_0000000140FCFB60() {}
};

void sub_000000014105E540(Descriptor_0000000140FCFB60* pDescriptor, Value_0000000140FCFB60* pFirst, Value_0000000140FCFB60* pSecond);   // 0x000000014105E540

// 0x0000000140FCFB60
void sub_0000000140FCFB60(const Descriptor_0000000140FCFB60* pSource, const Value_0000000140FCFB60* pFirst, const Value_0000000140FCFB60* pSecond)
{
    int nWidth = pSource->nWidth ? pSource->nWidth : 12;
    Descriptor_0000000140FCFB60 tDescriptor;
    tDescriptor.pData = pSource->pData;
    tDescriptor.nFirst = pSource->nFirst;
    tDescriptor.nWidth = nWidth;
    Value_0000000140FCFB60 tFirst = *pFirst;
    Value_0000000140FCFB60 tSecond = *pSecond;
    sub_000000014105E540(&tDescriptor, &tFirst, &tSecond);
}
