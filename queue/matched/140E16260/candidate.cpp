// Copies the contents of one packed array pair into another of the same shape.
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

#pragma pack(push, 4)
struct Arrays_140E16260
{
    unsigned short nFlags;
    unsigned short nKind;
    int nWords;
    unsigned int* pWords;
    int nBytes;
    unsigned char* pBytes;
};
#pragma pack(pop)

struct Holder_140E16260
{
    void* pVtable;
    Arrays_140E16260* pArrays;
};

// 0x0000000140E16260
void sub_0000000140E16260(Holder_140E16260* pDest, const Holder_140E16260* pSource)
{
    const Arrays_140E16260* pFrom = pSource->pArrays;
    Arrays_140E16260* pTo = pDest->pArrays;
    pTo->nKind = pFrom->nKind;
    memcpy(pTo->pWords, pFrom->pWords, pTo->nWords * 4);
    memcpy(pTo->pBytes, pFrom->pBytes, pTo->nBytes);
}
