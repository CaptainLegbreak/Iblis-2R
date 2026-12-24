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

void sub_00000014105E940(Descriptor_140F4B830* pDescriptor, Value_140F4B830* pFirst, Value_140F4B830* pSecond, Value_140F4B830* pThird);   // 0x00000014105E940

// 0x000000140FCFB00
void sub_000000140FCFB00(const Descriptor_140F4B830* pSource, const Value_140F4B830* pFirst, const Value_140F4B830* pSecond, const Value_140F4B830* pThird)
{
    int nWidth = pSource->nWidth ? pSource->nWidth : 12;
    Descriptor_140F4B830 tDescriptor;
    tDescriptor.pData = pSource->pData;
    tDescriptor.nFirst = pSource->nFirst;
    tDescriptor.nWidth = nWidth;
    Value_140F4B830 tFirst = *pFirst;
    Value_140F4B830 tSecond = *pSecond;
    Value_140F4B830 tThird = *pThird;
    sub_00000014105E940(&tDescriptor, &tFirst, &tSecond, &tThird);
}
