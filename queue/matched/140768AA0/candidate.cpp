// libwebm (BSD-style licence, (c) The WebM project authors)'s mkvparser::UnserializeString.
class IMkvReader
{
public:
    virtual int Read(long long nPos, long nLength, unsigned char* pBuffer) = 0;
    virtual int Length(long long* pTotal, long long* pAvailable) = 0;
};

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


// new (nothrow): answers nothing when the memory ran out.
__forceinline void* AllocateOrNull(unsigned long long nSize)
{
    void* const p = Allocate(nSize);
    if (!p)
        return nullptr;
    return p;
}
struct nothrow_t {};
static const nothrow_t nothrow;
__forceinline void* operator new[](unsigned long long nSize, const nothrow_t&) noexcept
{
    return AllocateOrNull(nSize);
}
__forceinline void DeleteArray(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
// libwebm's SafeArrayAlloc: answers nothing for no or for too many elements.
__forceinline char* SafeArrayAlloc(unsigned long long nCount, unsigned long long nElementSize)
{
    if (nCount == 0 || nElementSize == 0)
        return nullptr;
    const unsigned long long nBytes = nCount * nElementSize;
    if (nBytes > 0x80000000ULL)
        return nullptr;
    return static_cast<char*>(AllocateOrNull(nBytes));
}

// 0x0000000140768AA0
long sub_140768AA0(IMkvReader* pReader, long long pos, long long size, char*& str)
{
    DeleteArray(str);
    str = nullptr;
    if (static_cast<unsigned long long>(size) > 20000000)
        return -2;
    const long required_size = static_cast<long>(size) + 1;
    str = SafeArrayAlloc(1, required_size);
    if (str == nullptr)
        return -2;
    unsigned char* const buf = reinterpret_cast<unsigned char*>(str);
    const long status = pReader->Read(pos, static_cast<long>(size), buf);
    if (status)
    {
        DeleteArray(str);
        str = nullptr;
        return status;
    }
    str[required_size - 1] = '\0';
    return 0;
}
