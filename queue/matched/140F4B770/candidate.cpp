// Forwards copies of the two values to 0x140FCBDB0 with a descriptor taken from the source, its width defaulting to 12 when unset.
struct Descriptor_0000000140F4B770
{
    void* pData;
    int nFirst;
    int nWidth;

    Descriptor_0000000140F4B770() {}
};

struct Value_0000000140F4B770
{
    float fX, fY, fZ, fW;

    Value_0000000140F4B770() {}
};

void sub_0000000140FCBDB0(Descriptor_0000000140F4B770* pDescriptor, Value_0000000140F4B770* pFirst, Value_0000000140F4B770* pSecond);   // 0x0000000140FCBDB0

// 0x0000000140F4B770
void sub_0000000140F4B770(const Descriptor_0000000140F4B770* pSource, const Value_0000000140F4B770* pFirst, const Value_0000000140F4B770* pSecond)
{
    int nWidth = pSource->nWidth ? pSource->nWidth : 12;
    Descriptor_0000000140F4B770 tDescriptor;
    tDescriptor.pData = pSource->pData;
    tDescriptor.nFirst = pSource->nFirst;
    tDescriptor.nWidth = nWidth;
    Value_0000000140F4B770 tFirst = *pFirst;
    Value_0000000140F4B770 tSecond = *pSecond;
    sub_0000000140FCBDB0(&tDescriptor, &tFirst, &tSecond);
}
