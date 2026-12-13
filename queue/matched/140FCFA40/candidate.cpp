// Forwards copies of the two values to 0x141050080 with a descriptor taken from the source, its width defaulting to 12 when unset.
struct Descriptor_0000000140FCFA40
{
    void* pData;
    int nFirst;
    int nWidth;

    Descriptor_0000000140FCFA40() {}
};

struct Value_0000000140FCFA40
{
    float fX, fY, fZ, fW;

    Value_0000000140FCFA40() {}
};

void sub_0000000141050080(Descriptor_0000000140FCFA40* pDescriptor, Value_0000000140FCFA40* pFirst, Value_0000000140FCFA40* pSecond);   // 0x0000000141050080

// 0x0000000140FCFA40
void sub_0000000140FCFA40(const Descriptor_0000000140FCFA40* pSource, const Value_0000000140FCFA40* pFirst, const Value_0000000140FCFA40* pSecond)
{
    int nWidth = pSource->nWidth ? pSource->nWidth : 12;
    Descriptor_0000000140FCFA40 tDescriptor;
    tDescriptor.pData = pSource->pData;
    tDescriptor.nFirst = pSource->nFirst;
    tDescriptor.nWidth = nWidth;
    Value_0000000140FCFA40 tFirst = *pFirst;
    Value_0000000140FCFA40 tSecond = *pSecond;
    sub_0000000141050080(&tDescriptor, &tFirst, &tSecond);
}
