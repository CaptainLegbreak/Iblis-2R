struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Deletable_00000001406A4420
{
    virtual ~Deletable_00000001406A4420();
};

extern Deletable_00000001406A4420* g_0000000141D21328;   // 0x0000000141D21328
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* BGSServiceOptions_reflection_;   // 0x0000000141E78C48
extern Deletable_00000001406A4420* g_0000000141D21320;   // 0x0000000141D21320
extern const ::google::protobuf::internal::GeneratedMessageReflection* SDKServiceOptions_reflection_;   // 0x0000000141E78C40
extern void* g_0000000141D21330;   // 0x0000000141D21330
extern void* g_0000000141D21318;   // 0x0000000141D21318

// Deletes four global objects and frees two global buffers (the globals are left as they are).
// 0x00000001412389E0
void sub_00000001412389E0()
{
    delete g_0000000141D21328;
    delete ((Deletable_00000001406A4420*)BGSServiceOptions_reflection_);
    delete g_0000000141D21320;
    delete ((Deletable_00000001406A4420*)SDKServiceOptions_reflection_);
    IAllocator* pAllocator = GetAllocator();
    if (g_0000000141D21330 != nullptr)
        pAllocator->Free(g_0000000141D21330);
    pAllocator = GetAllocator();
    if (g_0000000141D21318 != nullptr)
        pAllocator->Free(g_0000000141D21318);
}
