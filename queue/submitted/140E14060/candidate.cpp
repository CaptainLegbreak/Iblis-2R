// Copies both int arrays of the other object's table into this one's (counts taken from this one).
extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);

#pragma pack(push, 4)
struct Arrays_0000000140E14060
{
    int nUnk0x00;
    int nFirst;            // 0x04
    int* pFirst;           // 0x08
    int nSecond;           // 0x10
    int* pSecond;          // 0x14
};
#pragma pack(pop)

struct Holder_0000000140E14060
{
    void* pUnk0x00;
    Arrays_0000000140E14060* pArrays;   // 0x08
};

// 0x0000000140E14060
void sub_0000000140E14060(Holder_0000000140E14060* pThis, const Holder_0000000140E14060* pOther)
{
    Arrays_0000000140E14060* pDst = pThis->pArrays;
    const Arrays_0000000140E14060* pSrc = pOther->pArrays;
    memcpy(pDst->pFirst, pSrc->pFirst, pDst->nFirst * 4);
    memcpy(pDst->pSecond, pSrc->pSecond, pDst->nSecond * 4);
}
