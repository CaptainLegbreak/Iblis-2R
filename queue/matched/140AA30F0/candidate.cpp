// Reads bytes of an archive file out of a copy of the whole file, which the first read loads and hashes.
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct MD5Context_140AADDC0
{
    unsigned int state[4];                  // 0x00
    unsigned int count[2];                  // 0x10
    unsigned char buffer[64];               // 0x18
};
struct File_140AA2F20
{
    char unk0x000[0x144];
    unsigned int nSize;                     // 0x144
    char unk0x148[0x60];
    unsigned int nHashed;                   // 0x1A8: how much of the file the hashes below cover
    int bHasCrc;                            // 0x1AC
    int nCrcState;                          // 0x1B0: 2 while the hash is being made
    unsigned int nCrc;                      // 0x1B4
    int bHasMd5;                            // 0x1B8
    int nMd5State;                          // 0x1BC
    MD5Context_140AADDC0 tMd5;              // 0x1C0
    char unk0x218[0x10];
    unsigned char* pCache;                  // 0x228
    unsigned int nPosition;                 // 0x230
    unsigned int nCached;                   // 0x234
};

unsigned int sub_0000000140AA2F20(File_140AA2F20* pFile, int nLocation, void* pBuffer, int nBytes);   // 0x0000000140AA2F20
void sub_0000000140AADDC0(MD5Context_140AADDC0* context, const unsigned char* input, unsigned int inputLen);   // 0x0000000140AADDC0
extern "C" unsigned long crc32_little(unsigned long crc, const unsigned char* buf, unsigned long long len);   // 0x0000000140B5D0B0
extern int g_0000000141CFBE84;   // 0x0000000141CFBE84

inline void MD5Init(MD5Context_140AADDC0* context)
{
    context->count[0] = context->count[1] = 0;
    context->state[0] = 0x67452301;
    context->state[1] = 0xEFCDAB89;
    context->state[2] = 0x98BADCFE;
    context->state[3] = 0x10325476;
}
struct Bytes_140AA30F0
{
    const unsigned char* p;
    unsigned long long n;
};
inline unsigned int Crc(unsigned int nCrc, const Bytes_140AA30F0& t)
{
    return t.p ? crc32_little(nCrc, t.p, t.n) : 0;
}
inline void BeginHash(File_140AA2F20* pFile)
{
    if (pFile->bHasMd5 && g_0000000141CFBE84)
    {
        pFile->nHashed = 0;
        MD5Init(&pFile->tMd5);
        pFile->nMd5State = 2;
    }
    else if (pFile->bHasCrc)
    {
        pFile->nCrcState = 2;
        pFile->nCrc = 0;
        pFile->nHashed = 0;
    }
}
inline void HashCache(File_140AA2F20* pFile, unsigned int nBytes)
{
    if (pFile->bHasMd5 && pFile->nMd5State == 2)
    {
        sub_0000000140AADDC0(&pFile->tMd5, pFile->pCache, nBytes);
        pFile->nHashed += pFile->nCached;
    }
    else if (pFile->bHasCrc && pFile->nCrcState == 2)
    {
        Bytes_140AA30F0 t;
        t.p = pFile->pCache;
        t.n = nBytes;
        pFile->nCrc = Crc(pFile->nCrc, t);
        pFile->nHashed += nBytes;
    }
}

// 0x0000000140AA30F0
unsigned int sub_0000000140AA30F0(File_140AA2F20* pFile, unsigned int nOffset, void* pBuffer, unsigned int nBytes)
{
    if (pFile->nSize <= nOffset)
        return 0;
    if (nBytes >= pFile->nSize - nOffset)
        nBytes = pFile->nSize - nOffset;
    if (nBytes == 0)
        return 0;
    if (!pFile->pCache)
    {
        pFile->pCache = (unsigned char*)sub_0000000140B3AC60()->Allocate(pFile->nSize, 16);
        BeginHash(pFile);
        const unsigned int nRead = sub_0000000140AA2F20(pFile, 0, pFile->pCache, pFile->nSize);
        pFile->nCached = nRead;
        if (nRead != pFile->nSize)
        {
            sub_0000000140B3AC60()->Free(pFile->pCache);
            pFile->pCache = nullptr;
            return 0;
        }
        pFile->nPosition = 0;
        HashCache(pFile, pFile->nCached);
    }
    memcpy(pBuffer, pFile->pCache + nOffset, nBytes);
    return nBytes;
}
