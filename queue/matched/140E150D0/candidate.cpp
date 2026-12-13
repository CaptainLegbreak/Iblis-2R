// Copies the contents of one packed word and half-word arrays into another of the same shape.
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

#pragma pack(push, 4)
struct Arrays_140E150D0
{
    unsigned short nFlags;
    unsigned short nKind;
    int nWords;
    unsigned int* pWords;
    int nHalves;
    unsigned short* pHalves;
};
#pragma pack(pop)

struct Holder_140E150D0
{
    void* pVtable;
    Arrays_140E150D0* pArrays;
};

// 0x0000000140E150D0
void sub_0000000140E150D0(Holder_140E150D0* pDest, const Holder_140E150D0* pSource)
{
    const Arrays_140E150D0* pFrom = pSource->pArrays;
    Arrays_140E150D0* pTo = pDest->pArrays;
    pTo->nKind = pFrom->nKind;
    memcpy(pTo->pWords, pFrom->pWords, pTo->nWords * 4);
    memcpy(pTo->pHalves, pFrom->pHalves, pTo->nHalves * sizeof(unsigned short));
}
