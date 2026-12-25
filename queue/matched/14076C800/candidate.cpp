class IMkvReader;
struct Stream_140768600;
long long sub_0000000140768600(Stream_140768600* pReader, long long nPos, int* pLength);   // 0x0000000140768600
long long ReadUInt(IMkvReader* pReader, long long nPos, long& nLength);   // 0x00000001407684E0
struct Reader_1407687F0;
long long sub_00000001407687F0(Reader_1407687F0* pReader, long long nOffset, long long nBytes);   // 0x00000001407687F0
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
static IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
__forceinline void* Allocate(unsigned long long nSize)
{
    IAllocator* pAllocator = GetAllocator();
    if (nSize == 0)
        nSize = 1;
    return pAllocator->Alloc(nSize, 16);
}

__forceinline long long ReadID(IMkvReader* pReader, long long nPos, long& nLength)
{
    return sub_0000000140768600(reinterpret_cast<Stream_140768600*>(pReader), nPos, reinterpret_cast<int*>(&nLength));
}
__forceinline long long UnserializeUInt(IMkvReader* pReader, long long nPos, long long nSize)
{
    return sub_00000001407687F0(reinterpret_cast<Reader_1407687F0*>(pReader), nPos, nSize);
}
// libwebm's ParseElementHeader: reads an element's id and size at nPos and moves nPos to its data.
__forceinline long ParseElementHeader(IMkvReader* pReader, long long& nPos, long long nStop, long long& nId, long long& nSize)
{
    if (nStop >= 0 && nPos >= nStop)
        return -2;
    long nLength;
    nId = ReadID(pReader, nPos, nLength);
    if (nId < 0)
        return -2;
    nPos += nLength;
    if (nStop >= 0 && nPos >= nStop)
        return -2;
    nSize = ReadUInt(pReader, nPos, nLength);
    if (nSize < 0 || nLength < 1 || nLength > 8)
        return -2;
    nPos += nLength;
    if (static_cast<unsigned long long>(nPos) > 0x7FFFFFFFFFFFFFFFULL)
        return -2;
    if (nStop >= 0 && nPos > nStop)
        return -2;
    return 0;
}
// libwebm's ParseElementHeader: reads an element's id and size at nPos and moves nPos to its data.
// The same with the length kept by the caller.
__forceinline long ParseElementHeaderInto(IMkvReader* pReader, long long& nPos, long long nStop, long long& nId, long long& nSize, long& nLength)
{
    if (nStop >= 0 && nPos >= nStop)
        return -2;
    nId = ReadID(pReader, nPos, nLength);
    if (nId < 0)
        return -2;
    nPos += nLength;
    if (nStop >= 0 && nPos >= nStop)
        return -2;
    nSize = ReadUInt(pReader, nPos, nLength);
    if (nSize < 0)
        return -2;
    const long long nWide = nLength;
    if (static_cast<long>(nWide) < 1 || static_cast<long>(nWide) > 8)
        return -2;
    nPos += nWide;
    if (static_cast<unsigned long long>(nPos) > 0x7FFFFFFFFFFFFFFFULL)
        return -2;
    if (nStop >= 0 && nPos > nStop)
        return -2;
    return 0;
}

__forceinline void FreeArray(void* pArray)
{
    IAllocator* const pAllocator = GetAllocator();
    if (pArray)
        pAllocator->Free(pArray);
}
struct ReaderVtbl_14076C800
{
    int (*pfnRead)(IMkvReader* pThis, long long nPos, long nLength, unsigned char* pBuffer);    // 0x00
};
struct Reader_14076C800
{
    const ReaderVtbl_14076C800* pVtbl;
};
__forceinline int Read(IMkvReader* pReader, long long nPos, long nLength, unsigned char* pBuffer)
{
    int (*const pfnRead)(IMkvReader*, long long, long, unsigned char*) = reinterpret_cast<Reader_14076C800*>(pReader)->pVtbl->pfnRead;
    return pfnRead(pReader, nPos, nLength, pBuffer);
}
// libwebm's SafeArrayAlloc: answers nothing for no or for too many elements.
__forceinline unsigned char* SafeArrayAlloc(unsigned long long nCount, unsigned long long nElementSize)
{
    if (nCount == 0 || nElementSize == 0)
        return nullptr;
    if (nElementSize > 0x80000000ULL / nCount)
        return nullptr;
    return static_cast<unsigned char*>(Allocate(nCount * nElementSize));
}
struct AesSettings_14076C800
{
    unsigned long long nCipherMode;     // 0x00

    __forceinline AesSettings_14076C800() : nCipherMode(1) {}
};
// libwebm's ContentEncryption.
struct Encryption_14076C800
{
    unsigned long long nAlgo;
    unsigned char* pKeyId;
    unsigned long long nKeyIdLength;
    unsigned char* pSignature;
    unsigned long long nSignatureLength;
    unsigned char* pSignatureKeyId;
    unsigned long long nSignatureKeyIdLength;
    unsigned long long nSignatureAlgo;
    unsigned long long nSignatureHashAlgo;
    AesSettings_14076C800 tAesSettings;

    __forceinline Encryption_14076C800()
        : nAlgo(0),
          pKeyId(nullptr),
          nKeyIdLength(0),
          pSignature(nullptr),
          nSignatureLength(0),
          pSignatureKeyId(nullptr),
          nSignatureKeyIdLength(0),
          nSignatureAlgo(0),
          nSignatureHashAlgo(0)
    {
    }
};
// libwebm's ContentEncoding.
struct ContentEncoding_14076C800
{
    __forceinline static long ParseAesSettings(long long nStart, long long nSize, IMkvReader* pReader, AesSettings_14076C800* pSettings)
    {
        long long nPos = nStart;
        const long long nStop = nStart + nSize;
        while (nPos < nStop)
        {
            long long nId, nElementSize;
            long nStatus = ParseElementHeader(pReader, nPos, nStop, nId, nElementSize);
            if (nStatus < 0)
                return nStatus;
            if (nId == 0x47E8)
            {
                pSettings->nCipherMode = UnserializeUInt(pReader, nPos, nElementSize);
                if (pSettings->nCipherMode != 1)
                    return -2;
            }
            nPos += nElementSize;
            if (nPos > nStop)
                return -2;
        }
        return 0;
    }
};

// Reads the elements that describe a track's encryption. The function never needs its object: the original keeps the length of an
// element's head where that parameter is saved (non-original: written so by hand).
// 0x000000014076C800
long sub_000000014076C800(ContentEncoding_14076C800* pThis, long long nStart, long long nSize, IMkvReader* pReader, Encryption_14076C800* pEncryption)
{
    long long nPos = nStart;
    const long long nStop = nStart + nSize;
    while (nPos < nStop)
    {
        long long nId, nElementSize;
        long nStatus = ParseElementHeaderInto(pReader, nPos, nStop, nId, nElementSize, reinterpret_cast<long&>(pThis));
        if (nStatus < 0)
            return nStatus;
        if (nId == 0x47E1)
        {
            pEncryption->nAlgo = UnserializeUInt(pReader, nPos, nElementSize);
            if (pEncryption->nAlgo != 5)
                return -2;
        }
        else if (nId == 0x47E2)
        {
            FreeArray(pEncryption->pKeyId);
            pEncryption->pKeyId = nullptr;
            pEncryption->nKeyIdLength = 0;
            if (nElementSize <= 0)
                return -2;
            const unsigned long long nLength = static_cast<unsigned long long>(nElementSize);
            unsigned char* const pBuffer = SafeArrayAlloc(1, nLength);
            if (!pBuffer)
                return -1;
            const int nRead = Read(pReader, nPos, static_cast<long>(nLength), pBuffer);
            if (nRead)
            {
                FreeArray(pBuffer);
                return nStatus;
            }
            pEncryption->pKeyId = pBuffer;
            pEncryption->nKeyIdLength = nLength;
        }
        else if (nId == 0x47E3)
        {
            FreeArray(pEncryption->pSignature);
            pEncryption->pSignature = nullptr;
            pEncryption->nSignatureLength = 0;
            if (nElementSize <= 0)
                return -2;
            const unsigned long long nLength = static_cast<unsigned long long>(nElementSize);
            unsigned char* const pBuffer = SafeArrayAlloc(1, nLength);
            if (!pBuffer)
                return -1;
            const int nRead = Read(pReader, nPos, static_cast<long>(nLength), pBuffer);
            if (nRead)
            {
                FreeArray(pBuffer);
                return nStatus;
            }
            pEncryption->pSignature = pBuffer;
            pEncryption->nSignatureLength = nLength;
        }
        else if (nId == 0x47E4)
        {
            FreeArray(pEncryption->pSignatureKeyId);
            pEncryption->pSignatureKeyId = nullptr;
            pEncryption->nSignatureKeyIdLength = 0;
            if (nElementSize <= 0)
                return -2;
            const unsigned long long nLength = static_cast<unsigned long long>(nElementSize);
            unsigned char* const pBuffer = SafeArrayAlloc(1, nLength);
            if (!pBuffer)
                return -1;
            const int nRead = Read(pReader, nPos, static_cast<long>(nLength), pBuffer);
            if (nRead)
            {
                FreeArray(pBuffer);
                return nStatus;
            }
            pEncryption->pSignatureKeyId = pBuffer;
            pEncryption->nSignatureKeyIdLength = nLength;
        }
        else if (nId == 0x47E5)
        {
            pEncryption->nSignatureAlgo = UnserializeUInt(pReader, nPos, nElementSize);
        }
        else if (nId == 0x47E6)
        {
            pEncryption->nSignatureHashAlgo = UnserializeUInt(pReader, nPos, nElementSize);
        }
        else if (nId == 0x47E7)
        {
            const long nParsed = ContentEncoding_14076C800::ParseAesSettings(nPos, nElementSize, pReader, &pEncryption->tAesSettings);
            if (nParsed)
                return nParsed;
        }
        nPos += nElementSize;
        if (nPos > nStop)
            return -2;
    }
    return 0;
}
