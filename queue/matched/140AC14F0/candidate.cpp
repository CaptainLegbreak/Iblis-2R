// Appends a fixed entry to the pointer array at +0x60, growing it first when it is full.
struct SocketArray_140ACA350
{
    void* pOwner;                   // 0x00
    const void** pData;             // 0x08
    unsigned int nCount;            // 0x10
    unsigned int nCapacity;         // 0x14
};

struct ArrayOwner_140AC14F0
{
    char unk0x00[0x60];             // 0x00
    SocketArray_140ACA350 entries; // 0x60
};

void sub_0000000140AA1BC0(SocketArray_140ACA350* pArray, unsigned int nMinCapacity);   // 0x0000000140AA1BC0

// 0x0000000140AC14F0
bool sub_0000000140AC14F0(ArrayOwner_140AC14F0* pOwner)
{
    SocketArray_140ACA350* pArray = &pOwner->entries;
    if (pArray->nCount == pArray->nCapacity)
        sub_0000000140AA1BC0(pArray, pArray->nCount + 1);
    pArray->pData[pArray->nCount] = "";
    ++pArray->nCount;
    return true;
}
