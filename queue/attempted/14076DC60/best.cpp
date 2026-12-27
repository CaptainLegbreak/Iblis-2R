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

struct Object_1407683D0;
Object_1407683D0* sub_00000001407683D0(Object_1407683D0* pObject);   // 0x00000001407683D0
struct MasteringMetadata_14076DC60;
bool sub_000000014076D7C0(IMkvReader* pReader, long long nStart, long long nSize, MasteringMetadata_14076DC60** ppMetadata);   // 0x000000014076D7C0

// libwebm's Colour. A value that the file doesn't give stays at the largest number.
struct Colour_14076DC60
{
    long long nMatrixCoefficients;
    long long nBitsPerChannel;
    long long nChromaSubsamplingHorizontal;
    long long nChromaSubsamplingVertical;
    long long nCbSubsamplingHorizontal;
    long long nCbSubsamplingVertical;
    long long nChromaSitingHorizontal;
    long long nChromaSitingVertical;
    long long nRange;
    long long nTransferCharacteristics;
    long long nPrimaries;
    long long nMaxCll;
    long long nMaxFall;
    MasteringMetadata_14076DC60* pMasteringMetadata;

    __forceinline Colour_14076DC60()
        : nMatrixCoefficients(0x7FFFFFFFFFFFFFFFLL),
          nBitsPerChannel(0x7FFFFFFFFFFFFFFFLL),
          nChromaSubsamplingHorizontal(0x7FFFFFFFFFFFFFFFLL),
          nChromaSubsamplingVertical(0x7FFFFFFFFFFFFFFFLL),
          nCbSubsamplingHorizontal(0x7FFFFFFFFFFFFFFFLL),
          nCbSubsamplingVertical(0x7FFFFFFFFFFFFFFFLL),
          nChromaSitingHorizontal(0x7FFFFFFFFFFFFFFFLL),
          nChromaSitingVertical(0x7FFFFFFFFFFFFFFFLL),
          nRange(0x7FFFFFFFFFFFFFFFLL),
          nTransferCharacteristics(0x7FFFFFFFFFFFFFFFLL),
          nPrimaries(0x7FFFFFFFFFFFFFFFLL),
          nMaxCll(0x7FFFFFFFFFFFFFFFLL),
          nMaxFall(0x7FFFFFFFFFFFFFFFLL),
          pMasteringMetadata(nullptr)
    {
    }
    __forceinline ~Colour_14076DC60()
    {
        if (pMasteringMetadata)
            sub_00000001407683D0(reinterpret_cast<Object_1407683D0*>(pMasteringMetadata));
        pMasteringMetadata = nullptr;
    }
    static void* operator new(unsigned long long nSize) noexcept { return Allocate(nSize); }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
    static bool Parse(IMkvReader* pReader, long long nStart, long long nSize, Colour_14076DC60** ppColour);
};
// std::auto_ptr's part that is used here.
template <class T> struct Holder
{
    T* p;

    __forceinline explicit Holder(T* pObject) : p(pObject) {}
    __forceinline ~Holder() { delete p; }
    __forceinline T* operator->() const { return p; }
    __forceinline T* Release()
    {
        T* const pObject = p;
        p = nullptr;
        return pObject;
    }
};

// Reads a video track's color elements into a new object.
// 0x000000014076DC60
bool Colour_14076DC60::Parse(IMkvReader* pReader, long long nStart, long long nSize, Colour_14076DC60** ppColour)
{
    if (!pReader || *ppColour)
        return false;
    Holder<Colour_14076DC60> tColour(new Colour_14076DC60());
    if (!tColour.p)
        return false;
    const long long nEnd = nStart + nSize;
    long long nPos = nStart;
    while (nPos < nEnd)
    {
        long long nId = 0;
        long long nElementSize = 0;
        const long nStatus = ParseElementHeader(pReader, nPos, nEnd, nId, nElementSize);
        if (nStatus < 0)
            return false;
        if (nId == 0x55B1)
        {
            tColour->nMatrixCoefficients = UnserializeUInt(pReader, nPos, nElementSize);
            if (tColour->nMatrixCoefficients < 0)
                return false;
        }
        else if (nId == 0x55B2)
        {
            tColour->nBitsPerChannel = UnserializeUInt(pReader, nPos, nElementSize);
            if (tColour->nBitsPerChannel < 0)
                return false;
        }
        else if (nId == 0x55B3)
        {
            tColour->nChromaSubsamplingHorizontal = UnserializeUInt(pReader, nPos, nElementSize);
            if (tColour->nChromaSubsamplingHorizontal < 0)
                return false;
        }
        else if (nId == 0x55B4)
        {
            tColour->nChromaSubsamplingVertical = UnserializeUInt(pReader, nPos, nElementSize);
            if (tColour->nChromaSubsamplingVertical < 0)
                return false;
        }
        else if (nId == 0x55B5)
        {
            tColour->nCbSubsamplingHorizontal = UnserializeUInt(pReader, nPos, nElementSize);
            if (tColour->nCbSubsamplingHorizontal < 0)
                return false;
        }
        else if (nId == 0x55B6)
        {
            tColour->nCbSubsamplingVertical = UnserializeUInt(pReader, nPos, nElementSize);
            if (tColour->nCbSubsamplingVertical < 0)
                return false;
        }
        else if (nId == 0x55B7)
        {
            tColour->nChromaSitingHorizontal = UnserializeUInt(pReader, nPos, nElementSize);
            if (tColour->nChromaSitingHorizontal < 0)
                return false;
        }
        else if (nId == 0x55B8)
        {
            tColour->nChromaSitingVertical = UnserializeUInt(pReader, nPos, nElementSize);
            if (tColour->nChromaSitingVertical < 0)
                return false;
        }
        else if (nId == 0x55B9)
        {
            tColour->nRange = UnserializeUInt(pReader, nPos, nElementSize);
            if (tColour->nRange < 0)
                return false;
        }
        else if (nId == 0x55BA)
        {
            tColour->nTransferCharacteristics = UnserializeUInt(pReader, nPos, nElementSize);
            if (tColour->nTransferCharacteristics < 0)
                return false;
        }
        else if (nId == 0x55BB)
        {
            tColour->nPrimaries = UnserializeUInt(pReader, nPos, nElementSize);
            if (tColour->nPrimaries < 0)
                return false;
        }
        else if (nId == 0x55BC)
        {
            tColour->nMaxCll = UnserializeUInt(pReader, nPos, nElementSize);
            if (tColour->nMaxCll < 0)
                return false;
        }
        else if (nId == 0x55BD)
        {
            tColour->nMaxFall = UnserializeUInt(pReader, nPos, nElementSize);
            if (tColour->nMaxFall < 0)
                return false;
        }
        else if (nId == 0x55D0)
        {
            if (!sub_000000014076D7C0(pReader, nPos, nElementSize, &tColour->pMasteringMetadata))
                return false;
        }
        else
        {
            return false;
        }
        nPos += nElementSize;
        if (nPos > nEnd)
            return false;
    }
    *ppColour = tColour.Release();
    return true;
}
