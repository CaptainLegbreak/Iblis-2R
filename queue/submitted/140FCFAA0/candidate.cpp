// Forwards copies of the two values to 0x14105E100 with a descriptor taken from the source, its width defaulting to 12 when unset.
struct Descriptor_0000000140FCFAA0
{
    void* pData;
    int nFirst;
    int nWidth;

    Descriptor_0000000140FCFAA0() {}
};

struct Value_0000000140FCFAA0
{
    float fX, fY, fZ, fW;

    Value_0000000140FCFAA0() {}
};

void sub_000000014105E100(Descriptor_0000000140FCFAA0* pDescriptor, Value_0000000140FCFAA0* pFirst, Value_0000000140FCFAA0* pSecond);   // 0x000000014105E100

// 0x0000000140FCFAA0
void sub_0000000140FCFAA0(const Descriptor_0000000140FCFAA0* pSource, const Value_0000000140FCFAA0* pFirst, const Value_0000000140FCFAA0* pSecond)
{
    int nWidth = pSource->nWidth ? pSource->nWidth : 12;
    Descriptor_0000000140FCFAA0 tDescriptor;
    tDescriptor.pData = pSource->pData;
    tDescriptor.nFirst = pSource->nFirst;
    tDescriptor.nWidth = nWidth;
    Value_0000000140FCFAA0 tFirst = *pFirst;
    Value_0000000140FCFAA0 tSecond = *pSecond;
    sub_000000014105E100(&tDescriptor, &tFirst, &tSecond);
}
