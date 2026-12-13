// Forwards copies of the two values to 0x1410565D0 with a descriptor taken from the source, its width defaulting to 12 when unset.
struct Descriptor_0000000140FCF9E0
{
    void* pData;
    int nFirst;
    int nWidth;

    Descriptor_0000000140FCF9E0() {}
};

struct Value_0000000140FCF9E0
{
    float fX, fY, fZ, fW;

    Value_0000000140FCF9E0() {}
};

void sub_00000001410565D0(Descriptor_0000000140FCF9E0* pDescriptor, Value_0000000140FCF9E0* pFirst, Value_0000000140FCF9E0* pSecond);   // 0x00000001410565D0

// 0x0000000140FCF9E0
void sub_0000000140FCF9E0(const Descriptor_0000000140FCF9E0* pSource, const Value_0000000140FCF9E0* pFirst, const Value_0000000140FCF9E0* pSecond)
{
    int nWidth = pSource->nWidth ? pSource->nWidth : 12;
    Descriptor_0000000140FCF9E0 tDescriptor;
    tDescriptor.pData = pSource->pData;
    tDescriptor.nFirst = pSource->nFirst;
    tDescriptor.nWidth = nWidth;
    Value_0000000140FCF9E0 tFirst = *pFirst;
    Value_0000000140FCF9E0 tSecond = *pSecond;
    sub_00000001410565D0(&tDescriptor, &tFirst, &tSecond);
}
