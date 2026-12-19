void* sub_0000000141585E48(unsigned long long nSize);   // 0x0000000141585E48
// iblis: differs the verified declaration is a placeholder void(); this jump thunk to the allocator takes a size and returns the block

struct Bits_1414D2E20
{
    int nUnknown00;                 // 0x00
    int nWords;                     // 0x04
    int nUnknown08;                 // 0x08
    unsigned int* pWords;           // 0x10
};

// Allocates and clears the storage for the given number of bits, rounded up with a word to spare; -2 when out of memory.
// 0x00000001414D2E20
int sub_00000001414D2E20(Bits_1414D2E20* pBits, int nCount)
{
    nCount += 64 - nCount % 32;
    pBits->pWords = (unsigned int*)sub_0000000141585E48(nCount * sizeof(unsigned int));
    if (!pBits->pWords)
        return -2;
    pBits->nUnknown00 = 0;
    pBits->nUnknown08 = 0;
    pBits->nWords = nCount;
    for (int i = 0; i < nCount; ++i)
        pBits->pWords[i] = 0;
    return 0;
}
