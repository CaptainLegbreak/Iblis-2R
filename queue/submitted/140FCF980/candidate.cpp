// Forwards copies of the two values to 0x141073F90 with a descriptor taken from the source, its width defaulting to 12 when unset.
struct Descriptor_0000000140FCF980
{
    void* pData;
    int nFirst;
    int nWidth;

    Descriptor_0000000140FCF980() {}
};

struct Value_0000000140FCF980
{
    float fX, fY, fZ, fW;

    Value_0000000140FCF980() {}
};

void sub_0000000141073F90(Descriptor_0000000140FCF980* pDescriptor, Value_0000000140FCF980* pFirst, Value_0000000140FCF980* pSecond);   // 0x0000000141073F90

// 0x0000000140FCF980
void sub_0000000140FCF980(const Descriptor_0000000140FCF980* pSource, const Value_0000000140FCF980* pFirst, const Value_0000000140FCF980* pSecond)
{
    int nWidth = pSource->nWidth ? pSource->nWidth : 12;
    Descriptor_0000000140FCF980 tDescriptor;
    tDescriptor.pData = pSource->pData;
    tDescriptor.nFirst = pSource->nFirst;
    tDescriptor.nWidth = nWidth;
    Value_0000000140FCF980 tFirst = *pFirst;
    Value_0000000140FCF980 tSecond = *pSecond;
    sub_0000000141073F90(&tDescriptor, &tFirst, &tSecond);
}
