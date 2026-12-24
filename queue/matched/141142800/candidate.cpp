// Ported by tools/clone_port.py from the verified 0x00000001411FC0C0 (sub_00000001411FC0C0): the same code once relocations are masked.
// 0x00000001411FC0C0: allocates and default-constructs a small generated message (0x28 bytes).

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

extern void* g_00000001416E5C08[];   // 0x00000001416E5C08
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

struct Message_1411FC0C0
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    void* pOneof;                           // 0x18
    int nOneofCase;                         // 0x20

    Message_1411FC0C0() : pVtbl(g_00000001416E5C08), pMetadata(0)
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        nOneofCase = 0;
    }
};

// 0x0000000141142800
Message_1411FC0C0* sub_0000000141142800()
{
    return new (GetAllocator()->Alloc(0x28, 0x10)) Message_1411FC0C0();
}
