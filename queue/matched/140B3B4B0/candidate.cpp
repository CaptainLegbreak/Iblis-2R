// Appends a fixed entry to the pointer array at +0x60, growing it first when it is full.
struct SocketArray_140B44310
{
    void* pOwner;                   // 0x00
    const void** pData;             // 0x08
    unsigned int nCount;            // 0x10
    unsigned int nCapacity;         // 0x14
};

struct ArrayOwner_140B3B4B0
{
    char unk0x00[0x60];             // 0x00
    SocketArray_140B44310 entries; // 0x60
};

void sub_0000000140B1BA90(SocketArray_140B44310* pArray, unsigned int nMinCapacity);   // 0x0000000140B1BA90

// 0x0000000140B3B4B0
bool sub_0000000140B3B4B0(ArrayOwner_140B3B4B0* pOwner)
{
    SocketArray_140B44310* pArray = &pOwner->entries;
    if (pArray->nCount == pArray->nCapacity)
        sub_0000000140B1BA90(pArray, pArray->nCount + 1);
    pArray->pData[pArray->nCount] = "";
    ++pArray->nCount;
    return true;
}
