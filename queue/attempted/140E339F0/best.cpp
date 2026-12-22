// Decodes a compressed block in one call: sets up the decoder on the stack (source range, model defaults and the
// format's magic), resets its frequency models, decodes up to nDstSize bytes, then runs the end-of-stream check
// (0x140E33B20, inlined) and reports how many bytes were written (none when the stream failed).
struct Models_140E32CA0
{
    char aData[0x3E68];
};
void sub_0000000140E32CA0(Models_140E32CA0* pModels);   // 0x0000000140E32CA0

struct Decoder_140E339F0
{
    const char* pBegin;                     // 0x00
    const char* pCursor;                    // 0x08
    const char* pMark;                      // 0x10
    const char* pEnd;                       // 0x18
    int aFirst[4];                          // 0x20
    int aSecond[4];                         // 0x30
    int n40;                                // 0x40
    unsigned int nMagic;                    // 0x44
    int nCount;                             // 0x48
    int n4C;                                // 0x4C
    int n50;                                // 0x50
    char pad54[4];
    unsigned long long nSize;               // 0x58
    char pad60[0x20];
    unsigned long long nWritten;            // 0x80
    Models_140E32CA0 tModels;               // 0x88
};
bool sub_0000000140E33890(Decoder_140E339F0* p, void* pOut, unsigned long long nBytes);   // 0x0000000140E33890
// iblis: differs the byte count is 64 bits wide (the function adds it to the output pointer); 0x140E33B20 only passes 16

// The end-of-stream check (0x140E33B20).
inline int Finish_140E339F0(Decoder_140E339F0* p)
{
    char buf[16] = {};
    if (p->nCount > 0) {
        if (!sub_0000000140E33890(p, buf, 0x10))
            return -1;
        if (p->nSize < 0x10)
            return -1;
    }
    return -(p->nCount != 0);
}

// 0x0000000140E339F0
int sub_0000000140E339F0(const char* pSrc, unsigned long long nSrcSize, void* pDst, unsigned long long nDstSize,
    unsigned long long* pWritten)
{
    Decoder_140E339F0 tDecoder;
    tDecoder.pMark = pSrc;
    tDecoder.pCursor = pSrc;
    tDecoder.pBegin = pSrc;
    tDecoder.pEnd = &pSrc[nSrcSize];
    for (int i = 0; i < 4; ++i)
        tDecoder.aFirst[i] = 1;
    tDecoder.nCount = 1;
    for (int i = 0; i < 4; ++i)
        tDecoder.aSecond[i] = 1;
    tDecoder.n50 = 0x10000;
    tDecoder.n4C = 0x10000;
    tDecoder.n40 = 1;
    sub_0000000140E32CA0(&tDecoder.tModels);
    tDecoder.nMagic = 0xFAC688;
    tDecoder.nSize = 0;
    tDecoder.nWritten = 0;
    int nResult = Finish_140E339F0(&tDecoder);
    sub_0000000140E33890(&tDecoder, pDst, nDstSize);
    *pWritten = tDecoder.nCount < 0 ? 0 : tDecoder.nWritten;
    return nResult;
}
