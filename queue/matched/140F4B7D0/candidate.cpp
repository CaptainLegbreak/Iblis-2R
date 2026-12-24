// Forwards copies of the two values to 0x140FD9E30 with a descriptor taken from the source, its width defaulting to 12 when unset.
struct Descriptor_0000000140F4B7D0
{
    void* pData;
    int nFirst;
    int nWidth;

    Descriptor_0000000140F4B7D0() {}
};

struct Value_0000000140F4B7D0
{
    float fX, fY, fZ, fW;

    Value_0000000140F4B7D0() {}
};

void sub_0000000140FD9E30(Descriptor_0000000140F4B7D0* pDescriptor, Value_0000000140F4B7D0* pFirst, Value_0000000140F4B7D0* pSecond);   // 0x0000000140FD9E30

// 0x0000000140F4B7D0
void sub_0000000140F4B7D0(const Descriptor_0000000140F4B7D0* pSource, const Value_0000000140F4B7D0* pFirst, const Value_0000000140F4B7D0* pSecond)
{
    int nWidth = pSource->nWidth ? pSource->nWidth : 12;
    Descriptor_0000000140F4B7D0 tDescriptor;
    tDescriptor.pData = pSource->pData;
    tDescriptor.nFirst = pSource->nFirst;
    tDescriptor.nWidth = nWidth;
    Value_0000000140F4B7D0 tFirst = *pFirst;
    Value_0000000140F4B7D0 tSecond = *pSecond;
    sub_0000000140FD9E30(&tDescriptor, &tFirst, &tSecond);
}
