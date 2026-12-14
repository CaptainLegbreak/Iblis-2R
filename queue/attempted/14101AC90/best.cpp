struct Target_14101AC90
{
    void* pData;                  // 0x00
    unsigned int nStride;         // 0x08
    unsigned int nCount;          // 0x0C
};

struct Indices_14101AC90
{
    unsigned char pad00[0x10];
    unsigned int* pIndices;       // 0x10
    unsigned int nCount;          // 0x18
};

bool sub_000000014101A8C0(Target_14101AC90* pTarget, Indices_14101AC90* pIndices, void* pArg3, void* pArg4, void* pArg5, unsigned int nIndex, void* pArg7, void* pArg8);   // 0x000000014101A8C0
void sub_0000000140805540(void* pData, int nId, int nSize);   // 0x0000000140805540

// Runs the pass for one entry; on failure fills the target with +infinity.
// 0x000000014101AC90
void sub_000000014101AC90(Target_14101AC90* pTarget, Indices_14101AC90* pIndices, void* pArg3, void* pArg4, void* pArg5, unsigned int nEntry, void* pArg7, void* pArg8)
{
    if (nEntry >= pIndices->nCount)
        return;
    if (sub_000000014101A8C0(pTarget, pIndices, pArg3, pArg4, pArg5, pIndices->pIndices[nEntry], pArg7, pArg8))
        return;
    unsigned int nSize = pTarget->nCount ? pTarget->nCount * pTarget->nStride : 0xC;
    sub_0000000140805540(pTarget->pData, 0x7F800000, nSize >> 2);
}
