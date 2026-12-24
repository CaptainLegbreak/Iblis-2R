// Ported by tools/clone_port.py from the verified 0x0000000141280C10 (sub_0000000141280C10): the same code once relocations are masked.
// 0x0000000141280C10: allocates and default-constructs a small generated message (0x28 bytes).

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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

extern void* g_00000001417D31F8[];   // 0x00000001417D31F8
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

struct Message_141280C10
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    void* pOneof;                           // 0x18
    int nOneofCase;                         // 0x20

    Message_141280C10() : pVtbl(g_00000001417D31F8), pMetadata(0)
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        nOneofCase = 0;
    }
};

// 0x00000001411C6F60
Message_141280C10* sub_00000001411C6F60()
{
    return new (GetAllocator()->Alloc(0x28, 0x10)) Message_141280C10();
}
