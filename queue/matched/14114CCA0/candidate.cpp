typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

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

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_00000001416E7760[];   // 0x00000001416E7760
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

// A protobuf message with a string and an int field.
struct Msg_000000014114CCA0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    ProtoString_14132B2C0* pName;       // 0x18
    char _unk20[0x08];                  // 0x20, not set here
    int nValue;                         // 0x28

    Msg_000000014114CCA0() : pVtbl(g_00000001416E7760), pMetadata(0)
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pName = pEmpty;
        nValue = 0;
    }
};

// Creates the message in memory from the default allocator (its factory's create).
// 0x000000014114CCA0
Msg_000000014114CCA0* sub_000000014114CCA0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_000000014114CCA0), 0x10);
    return pMemory ? new (pMemory) Msg_000000014114CCA0() : 0;
}
