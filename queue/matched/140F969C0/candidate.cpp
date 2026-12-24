struct Target_140F969C0
{
    void* pData;                  // 0x00
    unsigned int nStride;         // 0x08
    unsigned int nCount;          // 0x0C
};

struct Indices_140F969C0
{
    unsigned char pad00[0x10];
    unsigned int* pIndices;       // 0x10
    unsigned int nCount;          // 0x18
};

// The parameter is a small class of its own: that decides which register it is kept in.
struct IndexArg_140F969C0
{
    unsigned int nIndex;
    IndexArg_140F969C0(unsigned int nIndexIn) : nIndex(nIndexIn) {}
};

bool sub_0000000140F965F0(Target_140F969C0* pTarget, Indices_140F969C0* pIndices, void* pArg3, void* pArg4, void* pArg5, IndexArg_140F969C0 nIndex, void* pArg7, void* pArg8);   // 0x0000000140F965F0
// iblis: differs the argument is passed as a small class
void sub_0000000140794420(unsigned int* pData, unsigned int nBits, unsigned int nWords);   // 0x0000000140794420

// Runs the pass for one entry; on failure fills the target with +infinity.
// 0x0000000140F969C0
void sub_0000000140F969C0(Target_140F969C0* pTarget, Indices_140F969C0* pIndices, void* pArg3, void* pArg4, void* pArg5, unsigned int nEntry, void* pArg7, void* pArg8)
{
    if (nEntry >= pIndices->nCount)
        return;
    if (sub_0000000140F965F0(pTarget, pIndices, pArg3, pArg4, pArg5, pIndices->pIndices[nEntry], pArg7, pArg8))
        return;
    unsigned int nSize = pTarget->nCount ? pTarget->nCount * pTarget->nStride : 0xC;
    sub_0000000140794420((unsigned int*)pTarget->pData, 0x7F800000, nSize >> 2);
}
