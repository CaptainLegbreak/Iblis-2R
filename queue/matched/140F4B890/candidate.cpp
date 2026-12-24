// Forwards copies of the two values to 0x140FDA270 with a descriptor taken from the source, its width defaulting to 12 when unset.
struct Descriptor_0000000140F4B890
{
    void* pData;
    int nFirst;
    int nWidth;

    Descriptor_0000000140F4B890() {}
};

struct Value_0000000140F4B890
{
    float fX, fY, fZ, fW;

    Value_0000000140F4B890() {}
};

void sub_0000000140FDA270(Descriptor_0000000140F4B890* pDescriptor, Value_0000000140F4B890* pFirst, Value_0000000140F4B890* pSecond);   // 0x0000000140FDA270

// 0x0000000140F4B890
void sub_0000000140F4B890(const Descriptor_0000000140F4B890* pSource, const Value_0000000140F4B890* pFirst, const Value_0000000140F4B890* pSecond)
{
    int nWidth = pSource->nWidth ? pSource->nWidth : 12;
    Descriptor_0000000140F4B890 tDescriptor;
    tDescriptor.pData = pSource->pData;
    tDescriptor.nFirst = pSource->nFirst;
    tDescriptor.nWidth = nWidth;
    Value_0000000140F4B890 tFirst = *pFirst;
    Value_0000000140F4B890 tSecond = *pSecond;
    sub_0000000140FDA270(&tDescriptor, &tFirst, &tSecond);
}
