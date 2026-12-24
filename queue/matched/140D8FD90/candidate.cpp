// Copies both int arrays of the other object's table into this one's (counts taken from this one).

#include <cstring>

#pragma pack(push, 4)
struct Arrays_0000000140D8FD90
{
    int nUnk0x00;
    int nFirst;            // 0x04
    int* pFirst;           // 0x08
    int nSecond;           // 0x10
    int* pSecond;          // 0x14
};
#pragma pack(pop)

struct Holder_0000000140D8FD90
{
    void* pUnk0x00;
    Arrays_0000000140D8FD90* pArrays;   // 0x08
};

// 0x0000000140D8FD90
void sub_0000000140D8FD90(Holder_0000000140D8FD90* pThis, const Holder_0000000140D8FD90* pOther)
{
    Arrays_0000000140D8FD90* pDst = pThis->pArrays;
    const Arrays_0000000140D8FD90* pSrc = pOther->pArrays;
    memcpy(pDst->pFirst, pSrc->pFirst, pDst->nFirst * 4);
    memcpy(pDst->pSecond, pSrc->pSecond, pDst->nSecond * 4);
}
