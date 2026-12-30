class IMkvReader;
struct Stream_140768600;
__declspec(noalias) long long sub_0000000140768600(Stream_140768600* pReader, long long nPos, int* pLength);   // 0x0000000140768600
__declspec(noalias) long long ReadUInt(IMkvReader* pReader, long long nPos, long& nLength);   // 0x00000001407684E0
struct Reader_1407687F0;
__declspec(noalias) long long sub_00000001407687F0(Reader_1407687F0* pReader, long long nOffset, long long nBytes);   // 0x00000001407687F0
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
    void* p = pAllocator->Alloc(nSize, 16);
    if (!p)
        return nullptr;
    return p;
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

struct Buffer_140771880;
__declspec(noalias) Buffer_140771880* sub_0000000140771880(Buffer_140771880* pBuffer);   // 0x0000000140771880
struct Block_140771900;
__declspec(noalias) Block_140771900* sub_0000000140771900(Block_140771900* pThis);   // 0x0000000140771900

struct NoThrow_14076C170
{
};
extern const NoThrow_14076C170 tNoThrow_14076C170;
inline void* operator new[](unsigned long long nSize, const NoThrow_14076C170&) noexcept
{
    return Allocate(nSize);
}
__forceinline void FreeArray(void* pArray)
{
    IAllocator* const pAllocator = GetAllocator();
    if (pArray)
        pAllocator->Free(pArray);
}
struct ReaderVtbl_14076C170
{
    int (*pfnRead)(IMkvReader* pThis, long long nPos, long nLength, unsigned char* pBuffer);    // 0x00
};
struct Reader_14076C170
{
    const ReaderVtbl_14076C170* pVtbl;
};
__forceinline int Read(IMkvReader* pReader, long long nPos, long nLength, unsigned char* pBuffer)
{
    int (*const pfnRead)(IMkvReader*, long long, long, unsigned char*) = reinterpret_cast<Reader_14076C170*>(pReader)->pVtbl->pfnRead;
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
// libwebm's ContentCompression.
struct Compression_14076C170
{
    unsigned long long nAlgo;           // 0x00
    unsigned char* pSettings;           // 0x08
    unsigned long long nSettingsLength; // 0x10

    __forceinline Compression_14076C170() : nAlgo(0), pSettings(nullptr), nSettingsLength(0) {}
    static void* operator new(unsigned long long nSize) noexcept { return Allocate(nSize); }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
};
struct AesSettings_14076C170
{
    unsigned long long nCipherMode;     // 0x00

    __forceinline AesSettings_14076C170() : nCipherMode(1) {}
};
// libwebm's ContentEncryption.
struct Encryption_14076C170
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
    AesSettings_14076C170 tAesSettings;

    __forceinline Encryption_14076C170()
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

    static void* operator new(unsigned long long nSize) noexcept { return Allocate(nSize); }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
};
// libwebm's ContentEncoding.
struct ContentEncoding_14076C170
{
    Compression_14076C170** ppCompressions;        // 0x00
    Compression_14076C170** ppCompressionsEnd;     // 0x08
    Encryption_14076C170** ppEncryptions;          // 0x10
    Encryption_14076C170** ppEncryptionsEnd;       // 0x18
    unsigned long long nOrder;              // 0x20
    unsigned long long nScope;              // 0x28
    unsigned long long nType;               // 0x30

    __forceinline long ParseCompressionEntry(long long nStart, long long nSize, IMkvReader* pReader, Compression_14076C170* pCompression)
    {
        long long nPos = nStart;
        const long long nStop = nStart + nSize;
        unsigned char bValid = 0;
        while (nPos < nStop)
        {
            long long nId, nElementSize;
            long nStatus = ParseElementHeader(pReader, nPos, nStop, nId, nElementSize);
            if (nStatus < 0)
                return nStatus;
            if (nId == 0x4254)
            {
                const long long nAlgo = UnserializeUInt(pReader, nPos, nElementSize);
                if (nAlgo < 0)
                    return -2;
                pCompression->nAlgo = nAlgo;
                bValid = true;
            }
            else if (nId == 0x4255)
            {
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
                pCompression->pSettings = pBuffer;
                pCompression->nSettingsLength = nLength;
            }
            nPos += nElementSize;
            if (nPos > nStop)
                return -2;
        }
        if (!bValid)
            return -2;
        return 0;
    }
    __declspec(noalias) long ParseEncryptionEntry(long long nStart, long long nSize, IMkvReader* pReader, Encryption_14076C170* pEncryption);   // 0x000000014076C800
    long Parse(long long nStart, long long nSize, IMkvReader* pReader);
};

// Reads the elements that describe how a track's content is compressed or encrypted: counts the two kinds first.
// 0x000000014076C170
long ContentEncoding_14076C170::Parse(long long nStart, long long nSize, IMkvReader* pReader)
{
    long long nPos = nStart;
    const long long nStop = nStart + nSize;
    int nCompressions = 0;
    int nEncryptions = 0;
    while (nPos < nStop)
    {
        long long nId, nElementSize;
        long nStatus = ParseElementHeader(pReader, nPos, nStop, nId, nElementSize);
        if (nStatus < 0)
            return nStatus;
        if (nId == 0x5034)
            ++nCompressions;
        if (nId == 0x5035)
            ++nEncryptions;
        nPos += nElementSize;
        if (nPos > nStop)
            return -2;
    }
    if (nCompressions <= 0 && nEncryptions <= 0)
        return -1;
    if (nCompressions > 0)
    {
        ppCompressions = new (tNoThrow_14076C170) Compression_14076C170*[nCompressions];
        if (!ppCompressions)
            return -1;
        ppCompressionsEnd = ppCompressions;
    }
    if (nEncryptions > 0)
    {
        ppEncryptions = new (tNoThrow_14076C170) Encryption_14076C170*[nEncryptions];
        if (!ppEncryptions)
        {
            FreeArray(ppCompressions);
            return -1;
        }
        ppEncryptionsEnd = ppEncryptions;
    }
    nPos = nStart;
    while (nPos < nStop)
    {
        long long nId, nElementSize;
        long nStatus = ParseElementHeader(pReader, nPos, nStop, nId, nElementSize);
        if (nStatus < 0)
            return nStatus;
        if (nId == 0x5031)
        {
            nOrder = UnserializeUInt(pReader, nPos, nElementSize);
        }
        else if (nId == 0x5032)
        {
            nScope = UnserializeUInt(pReader, nPos, nElementSize);
            if (nScope < 1)
                return -1;
        }
        else if (nId == 0x5033)
        {
            nType = UnserializeUInt(pReader, nPos, nElementSize);
        }
        else if (nId == 0x5034)
        {
            Compression_14076C170* const pCompression = new Compression_14076C170();
            if (!pCompression)
                return -1;
            nStatus = ParseCompressionEntry(nPos, nElementSize, pReader, pCompression);
            if (nStatus)
            {
                sub_0000000140771880(reinterpret_cast<Buffer_140771880*>(pCompression));
                return nStatus;
            }
            *ppCompressionsEnd++ = pCompression;
        }
        else if (nId == 0x5035)
        {
            Encryption_14076C170* const pEncryption = new Encryption_14076C170();
            if (!pEncryption)
                return -1;
            nStatus = ParseEncryptionEntry(nPos, nElementSize, pReader, pEncryption);
            if (nStatus)
            {
                sub_0000000140771900(reinterpret_cast<Block_140771900*>(pEncryption));
                return nStatus;
            }
            *ppEncryptionsEnd++ = pEncryption;
        }
        nPos += nElementSize;
        if (nPos > nStop)
            return -2;
    }
    if (nPos != nStop)
        return -2;
    return 0;
}

