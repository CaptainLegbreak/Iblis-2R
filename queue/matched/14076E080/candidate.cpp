class IMkvReader;
struct Stream_140768600;
long long sub_0000000140768600(Stream_140768600* pReader, long long nPos, int* pLength);   // 0x0000000140768600
long long ReadUInt(IMkvReader* pReader, long long nPos, long& nLength);   // 0x00000001407684E0
struct Reader_1407687F0;
long long sub_00000001407687F0(Reader_1407687F0* pReader, long long nOffset, long long nBytes);   // 0x00000001407687F0
struct Stream_140768890;
int sub_0000000140768890(Stream_140768890* pStream, long long nOffset, unsigned long long nSize, double* pValue);   // 0x0000000140768890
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
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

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
__forceinline long UnserializeFloat(IMkvReader* pReader, long long nPos, long long nSize, double& fValue)
{
    return sub_0000000140768890(reinterpret_cast<Stream_140768890*>(pReader), nPos, nSize, &fValue);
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
Buffer_140771880* sub_0000000140771880(Buffer_140771880* pBuffer);   // 0x0000000140771880

struct ReaderVtbl_14076E080
{
    int (*pfnRead)(IMkvReader* pThis, long long nPos, long nLength, unsigned char* pBuffer);
};
// libwebm's SafeArrayAlloc: answers nothing for no or for too many elements.
__forceinline unsigned char* SafeArrayAlloc(unsigned long long nCount, unsigned long long nElementSize)
{
    if (nCount == 0 || nElementSize == 0)
        return nullptr;
    if (nElementSize > 0x80000000ULL / nCount)
        return nullptr;
    return static_cast<unsigned char*>(Allocate(nCount * nElementSize));
}
// libwebm's Projection. An angle that the file doesn't give stays at the largest number.
struct Projection_14076E080
{
    int nType;                              // 0x00
    unsigned char* pPrivateData;            // 0x08
    unsigned long long nPrivateDataLength;  // 0x10
    float fPoseYaw;                         // 0x18
    float fPosePitch;                       // 0x1C
    float fPoseRoll;                        // 0x20

    __forceinline Projection_14076E080()
        : nType(-1), pPrivateData(nullptr), nPrivateDataLength(0), fPoseYaw(3.402823466e+38F), fPosePitch(3.402823466e+38F),
          fPoseRoll(3.402823466e+38F)
    {
    }
    static void* operator new(unsigned long long nSize) noexcept { return Allocate(nSize); }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
    static bool Parse(IMkvReader* pReader, long long nStart, long long nSize, Projection_14076E080** ppProjection);
};
// std::auto_ptr's part that is used here.
template <class T> struct Holder
{
    T* p;

    __forceinline explicit Holder(T* pObject) : p(pObject) {}
    __forceinline ~Holder() { if (p) sub_0000000140771880(reinterpret_cast<Buffer_140771880*>(p)); }
    __forceinline T* operator->() const { return p; }
    __forceinline T* Release()
    {
        T* const pObject = p;
        p = nullptr;
        return pObject;
    }
};

// Reads a video track's projection elements into a new object.
// 0x000000014076E080
bool Projection_14076E080::Parse(IMkvReader* pReader, long long nStart, long long nSize, Projection_14076E080** ppProjection)
{
    if (!pReader || *ppProjection)
        return false;
    Holder<Projection_14076E080> tProjection(new Projection_14076E080());
    if (!tProjection.p)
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
        if (nId == 0x7671)
        {
            const long long nValue = UnserializeUInt(pReader, nPos, nElementSize);
            if (nValue < 0)
                return false;
            tProjection->nType = static_cast<int>(nValue);
        }
        else if (nId == 0x7672)
        {
            unsigned char* const pData = SafeArrayAlloc(1, nElementSize);
            if (!pData)
                return false;
            const ReaderVtbl_14076E080* const pVtbl = *reinterpret_cast<const ReaderVtbl_14076E080* const*>(pReader);
            int (*const pfnRead)(IMkvReader*, long long, long, unsigned char*) = pVtbl->pfnRead;
            const int nRead = pfnRead(pReader, nPos, static_cast<long>(nElementSize), pData);
            if (nRead)
            {
                GetAllocator()->Free(pData);
                return false;
            }
            tProjection->pPrivateData = pData;
            tProjection->nPrivateDataLength = static_cast<unsigned long long>(nElementSize);
        }
        else
        {
            double fValue = 0;
            const long long nParsed = UnserializeFloat(pReader, nPos, nElementSize, fValue);
            if (nParsed < 0 || fValue < -3.4028234663852886e+38 || fValue > 3.4028234663852886e+38 || (fValue > 0.0 && fValue < 1.1754943508222875e-38))
                return false;
            switch (nId)
            {
                case 0x7673:
                    tProjection->fPoseYaw = static_cast<float>(fValue);
                    break;
                case 0x7674:
                    tProjection->fPosePitch = static_cast<float>(fValue);
                    break;
                case 0x7675:
                    tProjection->fPoseRoll = static_cast<float>(fValue);
                    break;
                default:
                    return false;
            }
        }
        nPos += nElementSize;
        if (nPos > nEnd)
            return false;
    }
    *ppProjection = tProjection.Release();
    return true;
}
