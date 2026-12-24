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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Deletable_14123A780
{
    virtual ~Deletable_14123A780();
};

extern Deletable_14123A780* g_0000000141D211D0;   // 0x0000000141D211D0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* BGSMessageOptions_reflection_;   // 0x0000000141E78930
extern void* g_0000000141D211C8;   // 0x0000000141D211C8

// Deletes the two singletons, then frees the buffer through the default allocator.
// 0x0000000141211BA0
void sub_0000000141211BA0()
{
    delete g_0000000141D211D0;
    delete ((Deletable_14123A780*)BGSMessageOptions_reflection_);
    IAllocator* pAllocator = GetAllocator();
    if (g_0000000141D211C8)
        pAllocator->Free(g_0000000141D211C8);
}
