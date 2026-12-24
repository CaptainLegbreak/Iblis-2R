// Forwards copies of the two values to 0x140FD2300 with a descriptor taken from the source, its width defaulting to 12 when unset.
struct Descriptor_0000000140F4B710
{
    void* pData;
    int nFirst;
    int nWidth;

    Descriptor_0000000140F4B710() {}
};

struct Value_0000000140F4B710
{
    float fX, fY, fZ, fW;

    Value_0000000140F4B710() {}
};

void sub_0000000140FD2300(Descriptor_0000000140F4B710* pDescriptor, Value_0000000140F4B710* pFirst, Value_0000000140F4B710* pSecond);   // 0x0000000140FD2300

// 0x0000000140F4B710
void sub_0000000140F4B710(const Descriptor_0000000140F4B710* pSource, const Value_0000000140F4B710* pFirst, const Value_0000000140F4B710* pSecond)
{
    int nWidth = pSource->nWidth ? pSource->nWidth : 12;
    Descriptor_0000000140F4B710 tDescriptor;
    tDescriptor.pData = pSource->pData;
    tDescriptor.nFirst = pSource->nFirst;
    tDescriptor.nWidth = nWidth;
    Value_0000000140F4B710 tFirst = *pFirst;
    Value_0000000140F4B710 tSecond = *pSecond;
    sub_0000000140FD2300(&tDescriptor, &tFirst, &tSecond);
}
