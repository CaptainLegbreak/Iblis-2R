// Forwards copies of the three values to 0x14105E940 with a descriptor taken from the source, its width defaulting to 12 when unset.
struct Descriptor_140FCFB00
{
    void* pData;
    int nFirst;
    int nWidth;

    Descriptor_140FCFB00() {}
};

struct Value_140FCFB00
{
    float fX, fY, fZ, fW;

    Value_140FCFB00() {}
};

void sub_00000014105E940(Descriptor_140FCFB00* pDescriptor, Value_140FCFB00* pFirst, Value_140FCFB00* pSecond, Value_140FCFB00* pThird);   // 0x00000014105E940

// 0x000000140FCFB00
void sub_000000140FCFB00(const Descriptor_140FCFB00* pSource, const Value_140FCFB00* pFirst, const Value_140FCFB00* pSecond, const Value_140FCFB00* pThird)
{
    int nWidth = pSource->nWidth ? pSource->nWidth : 12;
    Descriptor_140FCFB00 tDescriptor;
    tDescriptor.pData = pSource->pData;
    tDescriptor.nFirst = pSource->nFirst;
    tDescriptor.nWidth = nWidth;
    Value_140FCFB00 tFirst = *pFirst;
    Value_140FCFB00 tSecond = *pSecond;
    Value_140FCFB00 tThird = *pThird;
    sub_00000014105E940(&tDescriptor, &tFirst, &tSecond, &tThird);
}
