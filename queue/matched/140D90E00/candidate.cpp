// Copies the contents of one packed word and half-word arrays into another of the same shape.

#include <cstring>

#pragma pack(push, 4)
struct Arrays_140D90E00
{
    unsigned short nFlags;
    unsigned short nKind;
    int nWords;
    unsigned int* pWords;
    int nHalves;
    unsigned short* pHalves;
};
#pragma pack(pop)

struct Holder_140D90E00
{
    void* pVtable;
    Arrays_140D90E00* pArrays;
};

// 0x0000000140D90E00
void sub_0000000140D90E00(Holder_140D90E00* pDest, const Holder_140D90E00* pSource)
{
    const Arrays_140D90E00* pFrom = pSource->pArrays;
    Arrays_140D90E00* pTo = pDest->pArrays;
    pTo->nKind = pFrom->nKind;
    memcpy(pTo->pWords, pFrom->pWords, pTo->nWords * 4);
    memcpy(pTo->pHalves, pFrom->pHalves, pTo->nHalves * sizeof(unsigned short));
}
