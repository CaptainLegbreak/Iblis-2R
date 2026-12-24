typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141701B58[];   // 0x0000000141701B58
struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

// A repeated field: element storage plus its counts.
struct Repeated_14120ECE0
{
    void* pFirst;                       // 0x00
    void* pSecond;                      // 0x08

    Repeated_14120ECE0() : pFirst(0), pSecond(0) {}
};

// The cached serialized size.
struct CachedSize_14120ECE0
{
    int nSize;

    CachedSize_14120ECE0() : nSize(0) {}
};

// A protobuf message with two scalar fields and one repeated field.
struct Msg_14120ECE0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned long long nFirst;          // 0x10
    unsigned long long volatile nSecond; // 0x18
    Repeated_14120ECE0 tRepeated;       // 0x20
    CachedSize_14120ECE0 tCachedSize;   // 0x30

    Msg_14120ECE0() : pVtbl(g_0000000141701B58), pMetadata(0)
    {
        ::google::protobuf::internal::GetEmptyString();
        nFirst = 0;
        nSecond = 0;
    }
};

// Creates a new message with the default allocator.
// 0x000000014120ECE0
Msg_14120ECE0* sub_000000014120ECE0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_14120ECE0), 0x10);
    return pMemory ? new (pMemory) Msg_14120ECE0() : 0;
}
