// libwebm (BSD-style licence, (c) The WebM project authors)'s mkvparser::EBMLHeader::Parse: finds and reads the header of the file.
class IMkvReader
{
public:
    virtual int Read(long long nPos, long nLength, unsigned char* pBuffer) = 0;
    virtual int Length(long long* pTotal, long long* pAvailable) = 0;
};

struct Stream_140768600;
long long sub_0000000140768600(Stream_140768600* pReader, long long nPos, int* pLength);   // 0x0000000140768600
long long ReadUInt(IMkvReader* pReader, long long nPos, long& nLength);   // 0x00000001407684E0
class IMkvReader_140768700;
long long sub_0000000140768700(IMkvReader_140768700* pReader, long long nPosition, long& nLength);   // 0x0000000140768700
struct Reader_1407687F0;
long long sub_00000001407687F0(Reader_1407687F0* pReader, long long nOffset, long long nBytes);   // 0x00000001407687F0
long sub_0000000140768AA0(IMkvReader* pReader, long long nPos, long long nSize, char*& pText);   // 0x0000000140768AA0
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
__forceinline long long GetUIntLength(IMkvReader* pReader, long long nPos, long& nLength)
{
    return sub_0000000140768700(reinterpret_cast<IMkvReader_140768700*>(pReader), nPos, nLength);
}
__forceinline long long UnserializeUInt(IMkvReader* pReader, long long nPos, long long nSize)
{
    return sub_00000001407687F0(reinterpret_cast<Reader_1407687F0*>(pReader), nPos, nSize);
}
__forceinline long UnserializeString(IMkvReader* pReader, long long nPos, long long nSize, char*& pText)
{
    return sub_0000000140768AA0(pReader, nPos, nSize, pText);
}
// libwebm's ParseElementHeader: reads an element's id and size at nPos and moves nPos to its data. nAt is nPos's value.
__forceinline long ParseElementHeader(IMkvReader* pReader, long long nAt, long long& nPos, long long nStop, long long& nId, long long& nSize)
{
    if (nStop >= 0 && nAt >= nStop)
        return -2;
    long nLength;
    nId = ReadID(pReader, nAt, nLength);
    if (nId < 0)
        return -2;
    nPos += nLength;
    if (nStop >= 0 && nPos >= nStop)
        return -2;
    nSize = ReadUInt(pReader, nPos, nLength);
    if (nSize < 0 || nLength < 1 || nLength > 8)
        return -2;
    const unsigned long long nCheck = static_cast<unsigned long long>(nPos) + nLength;
    if (nCheck > 0x7FFFFFFFFFFFFFFFULL)
        return -2;
    nPos += nLength;
    if (nStop >= 0 && nPos > nStop)
        return -2;
    return 0;
}

__forceinline void DeleteArray(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
// The game's one reader, which the caller's argument always is.
struct Reader_140C2B290;
extern Reader_140C2B290 g_00000001419560D0;   // 0x00000001419560D0
struct ReaderVtbl
{
    int (*pfnRead)(IMkvReader* pThis, long long nPos, long nLength, unsigned char* pBuffer);
};
__forceinline long ReadByte(IMkvReader* pReader, long long pos, unsigned char& b) { return pReader->Read(pos, 1, &b); }
struct EBMLHeader_140768BE0
{
    long long nVersion;             // 0x00
    long long nReadVersion;         // 0x08
    long long nMaxIdLength;         // 0x10
    long long nMaxSizeLength;       // 0x18
    char* pDocType;                 // 0x20
    long long nDocTypeVersion;      // 0x28
    long long nDocTypeReadVersion;  // 0x30

    __forceinline void Init(const long long& nPos, long long& nAt)
    {
        nVersion = 1;
        nReadVersion = 1;
        nMaxIdLength = 4;
        nMaxSizeLength = 8;
        if (pDocType)
        {
            DeleteArray(pDocType);
            nAt = nPos;
            pDocType = nullptr;
        }
        nDocTypeVersion = 1;
        nDocTypeReadVersion = 1;
    }
};

// 0x0000000140768BE0
long long sub_140768BE0(EBMLHeader_140768BE0* pThis, IMkvReader* pUnused, long long& pos)
{
    IMkvReader* const pReader = reinterpret_cast<IMkvReader*>(&g_00000001419560D0);
    long long total, available;
    long status = pReader->Length(&total, &available);
    if (status < 0)
        return status;
    pos = 0;
    const long long kMaxScanBytes = (available >= 1024) ? 1024 : available;
    unsigned char& scan_byte = reinterpret_cast<unsigned char&>(pUnused);
    scan_byte = 0;
    while (pos < kMaxScanBytes)
    {
        const ReaderVtbl* const pVtbl = *reinterpret_cast<const ReaderVtbl* const*>(pReader);
        status = pVtbl->pfnRead(pReader, pos, 1, &scan_byte);
        if (status < 0)
            return status;
        else if (status > 0)
            return -3;
        if (scan_byte == 0x1A)
            break;
        ++pos;
    }
    long long end;
    long long at;
    {
        long len = 0;
        const long long ebml_id = ReadID(pReader, pos, len);
        if (ebml_id == -3)
            return -3;
        if (len != 4 || ebml_id != 0x1A45DFA3)
            return -2;
        pos += 4;
        long long result = GetUIntLength(pReader, pos, len);
        if (result < 0)
            return -2;
        else if (result > 0)
            return -3;
        if (len < 1 || len > 8)
            return -2;
        if ((total >= 0) && ((total - pos) < len))
            return -2;
        if ((available - pos) < len)
            return pos + len;
        result = ReadUInt(pReader, pos, len);
        if (result < 0)
            return result;
        at = pos + len;
        pos = at;
        if ((total >= 0) && ((total - at) < result))
            return -2;
        if ((available - at) < result)
            return at + result;
        end = at + result;
    }
    pThis->Init(pos, at);
    while (at < end)
    {
        long long id, size;
        status = ParseElementHeader(pReader, at, pos, end, id, size);
        if (status < 0)
            return status;
        if (size == 0)
            return -2;
        if (id == 0x4286)
        {
            pThis->nVersion = UnserializeUInt(pReader, pos, size);
            if (pThis->nVersion <= 0)
                return -2;
        }
        else if (id == 0x42F7)
        {
            pThis->nReadVersion = UnserializeUInt(pReader, pos, size);
            if (pThis->nReadVersion <= 0)
                return -2;
        }
        else if (id == 0x42F2)
        {
            pThis->nMaxIdLength = UnserializeUInt(pReader, pos, size);
            if (pThis->nMaxIdLength <= 0)
                return -2;
        }
        else if (id == 0x42F3)
        {
            pThis->nMaxSizeLength = UnserializeUInt(pReader, pos, size);
            if (pThis->nMaxSizeLength <= 0)
                return -2;
        }
        else if (id == 0x4282)
        {
            if (pThis->pDocType)
                return -2;
            status = UnserializeString(pReader, pos, size, pThis->pDocType);
            if (status)
                return status;
        }
        else if (id == 0x4287)
        {
            pThis->nDocTypeVersion = UnserializeUInt(pReader, pos, size);
            if (pThis->nDocTypeVersion <= 0)
                return -2;
        }
        else if (id == 0x4285)
        {
            pThis->nDocTypeReadVersion = UnserializeUInt(pReader, pos, size);
            if (pThis->nDocTypeReadVersion <= 0)
                return -2;
        }
        at = pos + size;
        pos = at;
    }
    if (at != end)
        return -2;
    if (pThis->pDocType == nullptr || pThis->nDocTypeReadVersion <= 0 || pThis->nDocTypeVersion <= 0)
        return -2;
    if (pThis->nMaxIdLength <= 0 || pThis->nMaxIdLength > 4 || pThis->nMaxSizeLength <= 0 || pThis->nMaxSizeLength > 8)
        return -2;
    return 0;
}
