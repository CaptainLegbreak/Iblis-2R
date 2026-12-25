// Forwards copies of the three values to 0x140FDA670 with a descriptor taken from the source, its width defaulting to 12 when unset.
struct Descriptor_140F4B830
{
    void* pData;
    int nFirst;
    int nWidth;

    Descriptor_140F4B830() {}
};

struct Value_140F4B830
{
    float fX, fY, fZ, fW;

    Value_140F4B830() {}
};

void sub_0000000140FDA670(Descriptor_140F4B830* pDescriptor, Value_140F4B830* pFirst, Value_140F4B830* pSecond, Value_140F4B830* pThird);   // 0x0000000140FDA670

// 0x0000000140F4B830
void sub_0000000140F4B830(const Descriptor_140F4B830* pSource, const Value_140F4B830* pFirst, const Value_140F4B830* pSecond, const Value_140F4B830* pThird)
{
    int nWidth = pSource->nWidth ? pSource->nWidth : 12;
    Descriptor_140F4B830 tDescriptor;
    tDescriptor.pData = pSource->pData;
    tDescriptor.nFirst = pSource->nFirst;
    tDescriptor.nWidth = nWidth;
    Value_140F4B830 tFirst = *pFirst;
    Value_140F4B830 tSecond = *pSecond;
    Value_140F4B830 tThird = *pThird;
    sub_0000000140FDA670(&tDescriptor, &tFirst, &tSecond, &tThird);
}
