extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);

#pragma pack(push, 4)
struct Buffers_140E13E50
{
    char pad_0000[0x8];             // 0x00
    void* pFirst;                   // 0x08
    char pad_0010[0x4];             // 0x10
    void* pSecond;                  // 0x14
};
#pragma pack(pop)

struct Owner_140E13E50
{
    char pad_0000[0x8];             // 0x00
    Buffers_140E13E50* pBuffers;    // 0x08
};

// 0x0000000140E13E50
void sub_0000000140E13E50(Owner_140E13E50* pOwner, int nWidth, int nHeight, const void* pFirst, const void* pSecond)
{
    Buffers_140E13E50* pBuffers = pOwner->pBuffers;
    memcpy(pBuffers->pFirst, pFirst, nWidth * 4);
    memcpy(pBuffers->pSecond, pSecond, nWidth * nHeight * 4);
}
