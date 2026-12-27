class IMkvReader;
struct Stream_140768600;
long long sub_0000000140768600(Stream_140768600* pReader, long long nPos, int* pLength);   // 0x0000000140768600
long long ReadUInt(IMkvReader* pReader, long long nPos, long& nLength);   // 0x00000001407684E0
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
    const unsigned long long nCheck = static_cast<unsigned long long>(nPos) + nLength;
    if (nCheck > 0x7FFFFFFFFFFFFFFFULL)
        return -2;
    nPos += nLength;
    if (nStop >= 0 && nPos > nStop)
        return -2;
    return 0;
}

struct Object_1407683D0;
Object_1407683D0* sub_00000001407683D0(Object_1407683D0* pObject);   // 0x00000001407683D0

// libwebm's PrimaryChromaticity.
struct Chromaticity_14076D7C0
{
    float fX;                       // 0x00
    float fY;                       // 0x04

    __forceinline Chromaticity_14076D7C0() : fX(0), fY(0) {}
    static void* operator new(unsigned long long nSize) noexcept { return Allocate(nSize); }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }

    // Reads one of the two values, making the object if there is none yet.
    __forceinline static bool Parse(IMkvReader* pReader, long long nPos, long long nSize, bool bX, Chromaticity_14076D7C0** ppChromaticity, double& fValue)
    {
        if (!pReader)
            return false;
        if (!*ppChromaticity)
            *ppChromaticity = new Chromaticity_14076D7C0();
        if (!*ppChromaticity)
            return false;
        Chromaticity_14076D7C0* const p = *ppChromaticity;
        float* const pValue = bX ? &p->fX : &p->fY;
        fValue = 0;
        const long long nParsed = UnserializeFloat(pReader, nPos, nSize, fValue);
        if (nParsed < 0 || fValue < 0.0 || fValue > 1.0 || (fValue > 0.0 && fValue < 1.1754943508222875e-38))
            return false;
        *pValue = static_cast<float>(fValue);
        return true;
    }
};
// libwebm's MasteringMetadata. A brightness that the file doesn't give stays at the largest number.
struct MasteringMetadata_14076D7C0
{
    Chromaticity_14076D7C0* pRed;          // 0x00
    Chromaticity_14076D7C0* pGreen;        // 0x08
    Chromaticity_14076D7C0* pBlue;         // 0x10
    Chromaticity_14076D7C0* pWhitePoint;   // 0x18
    float fLuminanceMax;                   // 0x20
    float fLuminanceMin;                   // 0x24

    __forceinline MasteringMetadata_14076D7C0()
        : pRed(nullptr), pGreen(nullptr), pBlue(nullptr), pWhitePoint(nullptr), fLuminanceMax(3.402823466e+38F),
          fLuminanceMin(3.402823466e+38F)
    {
    }
    static void* operator new(unsigned long long nSize) noexcept { return Allocate(nSize); }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
    static bool Parse(IMkvReader* pReader, long long nStart, long long nSize, MasteringMetadata_14076D7C0** ppMetadata);
};
// std::auto_ptr's part that is used here.
template <class T> struct Holder
{
    T* p;

    __forceinline explicit Holder(T* pObject) : p(pObject) {}
    __forceinline ~Holder() { if (p) sub_00000001407683D0(reinterpret_cast<Object_1407683D0*>(p)); }
    __forceinline T* operator->() const { return p; }
    __forceinline T* Release()
    {
        T* const pObject = p;
        p = nullptr;
        return pObject;
    }
};

// Reads a video track's mastering metadata elements into a new object.
// 0x000000014076D7C0
bool MasteringMetadata_14076D7C0::Parse(IMkvReader* pReader, long long nStart, long long nSize, MasteringMetadata_14076D7C0** ppMetadata)
{
    if (!pReader || *ppMetadata)
        return false;
    Holder<MasteringMetadata_14076D7C0> tMetadata(new MasteringMetadata_14076D7C0());
    if (!tMetadata.p)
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
        double fValue;
        if (nId == 0x55D9)
        {
            fValue = 0;
            const long long nParsed = UnserializeFloat(pReader, nPos, nElementSize, fValue);
            if (fValue < -3.4028234663852886e+38 || fValue > 3.4028234663852886e+38 || (fValue > 0.0 && fValue < 1.1754943508222875e-38))
                return false;
            tMetadata->fLuminanceMax = static_cast<float>(fValue);
            if (nParsed < 0 || tMetadata->fLuminanceMax < 0.0 || tMetadata->fLuminanceMax > 9999.99)
                return false;
        }
        else if (nId == 0x55DA)
        {
            fValue = 0;
            const long long nParsed = UnserializeFloat(pReader, nPos, nElementSize, fValue);
            if (fValue < -3.4028234663852886e+38 || fValue > 3.4028234663852886e+38 || (fValue > 0.0 && fValue < 1.1754943508222875e-38))
                return false;
            tMetadata->fLuminanceMin = static_cast<float>(fValue);
            if (nParsed < 0 || tMetadata->fLuminanceMin < 0.0 || tMetadata->fLuminanceMin > 999.9999)
                return false;
        }
        else
        {
            bool bX = false;
            Chromaticity_14076D7C0** ppChromaticity;
            switch (nId)
            {
                case 0x55D1:
                case 0x55D2:
                    bX = nId == 0x55D1;
                    ppChromaticity = &tMetadata->pRed;
                    break;
                case 0x55D3:
                case 0x55D4:
                    bX = nId == 0x55D3;
                    ppChromaticity = &tMetadata->pGreen;
                    break;
                case 0x55D5:
                case 0x55D6:
                    bX = nId == 0x55D5;
                    ppChromaticity = &tMetadata->pBlue;
                    break;
                case 0x55D7:
                case 0x55D8:
                    bX = nId == 0x55D7;
                    ppChromaticity = &tMetadata->pWhitePoint;
                    break;
                default:
                    return false;
            }
            if (!Chromaticity_14076D7C0::Parse(pReader, nPos, nElementSize, bX, ppChromaticity, fValue))
                return false;
        }
        nPos += nElementSize;
        if (nPos > nEnd)
            return false;
    }
    *ppMetadata = tMetadata.Release();
    return true;
}
