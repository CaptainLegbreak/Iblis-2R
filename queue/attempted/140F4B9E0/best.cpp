// Forwards copies of the three values to 0x140FCB830 with a descriptor taken from the source, its width defaulting to 12 when unset.
struct Descriptor_140F4B9E0
{
    void* pData;
    int nFirst;
    int nWidth;

    Descriptor_140F4B9E0() {}
};

struct Value_140F4B9E0
{
    float fX, fY, fZ, fW;

    Value_140F4B9E0() {}
};

void sub_00000014104FB00(Descriptor_140F4B9E0* pDescriptor, Value_140F4B9E0* pFirst, Value_140F4B9E0* pSecond, Value_140F4B9E0* pThird);   // 0x00000014104FB00

// 0x000000140FCFCB0
void sub_000000140FCFCB0(const Descriptor_140F4B9E0* pSource, const Value_140F4B9E0* pFirst, const Value_140F4B9E0* pSecond, const Value_140F4B9E0* pThird)
{
    int nWidth = pSource->nWidth ? pSource->nWidth : 12;
    Descriptor_140F4B9E0 tDescriptor;
    tDescriptor.pData = pSource->pData;
    tDescriptor.nFirst = pSource->nFirst;
    tDescriptor.nWidth = nWidth;
    Value_140F4B9E0 tFirst = *pFirst;
    Value_140F4B9E0 tThird = *pThird;
    Value_140F4B9E0 tSecond = *pSecond;
    sub_00000014104FB00(&tDescriptor, &tFirst, &tSecond, &tThird);
}
