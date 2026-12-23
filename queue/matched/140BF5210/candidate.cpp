// Decodes one Huffman symbol the slow way, for codes longer than the fast table covers: reverses the next 16 bits,
// finds the code length from the per-length limits, then maps the code to its symbol.
struct BitStream_140BF5210
{
    unsigned char* pData;               // 0x00
    unsigned char* pEnd;                // 0x08
    int nBits;                          // 0x10
    unsigned int nBuffer;               // 0x14
};

struct Huffman_140BF5210
{
    unsigned short aFast[512];          // 0x000
    unsigned short aFirstCode[16];      // 0x400
    int aMaxCode[17];                   // 0x420
    unsigned short aFirstSymbol[16];    // 0x464
    unsigned char aSize[288];           // 0x484
    unsigned short aValue[288];         // 0x5A4
};

static __forceinline int BitReverse16_140BF5210(int n)
{
    n = ((n & 0xAAAA) >> 1) | ((n & 0x5555) << 1);
    n = ((n & 0xCCCC) >> 2) | ((n & 0x3333) << 2);
    n = ((n & 0xF0F0) >> 4) | ((n & 0x0F0F) << 4);
    n = ((n & 0xFF00) >> 8) | ((n & 0x00FF) << 8);
    return n;
}

static __forceinline int BitReverse_140BF5210(int v, int nBits)
{
    return BitReverse16_140BF5210(v) >> (16 - nBits);
}

struct stbi__zbuf;
struct stbi__zhuffman;

// 0x0000000140BF5210
int stbi__zhuffman_decode_slowpath(stbi__zbuf* a, stbi__zhuffman* z)
{
    BitStream_140BF5210* pStream = (BitStream_140BF5210*)a;
    Huffman_140BF5210* pTable = (Huffman_140BF5210*)z;
    int b, s, k;
    k = BitReverse_140BF5210(pStream->nBuffer, 16);
    for (s = 10; ; ++s)
        if (k < pTable->aMaxCode[s])
            break;
    if (s == 16)
        return -1;
    b = (k >> (16 - s)) - pTable->aFirstCode[s] + pTable->aFirstSymbol[s];
    pStream->nBuffer >>= s;
    pStream->nBits -= s;
    return pTable->aValue[b];
}
