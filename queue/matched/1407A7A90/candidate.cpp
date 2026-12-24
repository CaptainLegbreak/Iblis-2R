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

extern Deletable_00000001406A4420* FileOptions_default_instance_;   // 0x0000000141CFAF50
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* FileOptions_reflection_;   // 0x0000000141E0CEC0
extern Deletable_00000001406A4420* g_0000000141CFAF40;   // 0x0000000141CFAF40
extern const ::google::protobuf::internal::GeneratedMessageReflection* MessageOptions_reflection_;   // 0x0000000141E0CEC8
extern Deletable_00000001406A4420* LogMessageOptions_default_instance_;   // 0x0000000141CFAF58
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogMessageOptions_reflection_;   // 0x0000000141E0CEB0
extern Deletable_00000001406A4420* g_0000000141CFAF60;   // 0x0000000141CFAF60
extern const ::google::protobuf::internal::GeneratedMessageReflection* FieldOptions_reflection_;   // 0x0000000141E0CEB8
extern Deletable_00000001406A4420* LogFieldOptions_default_instance_;   // 0x0000000141CFAF38
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogFieldOptions_reflection_;   // 0x0000000141E0CED8
struct IProvider;
extern IProvider* g_0000000141CFB080;   // 0x0000000141CFB080
extern IProvider* g_0000000141CFAF68;   // 0x0000000141CFAF68
extern IProvider* g_0000000141CFAF70;   // 0x0000000141CFAF70
extern IProvider* g_0000000141CFAF48;   // 0x0000000141CFAF48
extern IProvider* g_0000000141CFAF78;   // 0x0000000141CFAF78

// Deletes 10 global objects and frees 5 global buffers (the globals are left as they are).
// 0x00000001407A7A90
void sub_00000001407A7A90()
{
    delete (*(Deletable_00000001406A4420**)&FileOptions_default_instance_);
    delete (*(Deletable_00000001406A4420**)&FileOptions_reflection_);
    delete (*(Deletable_00000001406A4420**)&g_0000000141CFAF40);
    delete (*(Deletable_00000001406A4420**)&MessageOptions_reflection_);
    delete (*(Deletable_00000001406A4420**)&LogMessageOptions_default_instance_);
    delete ((Deletable_00000001406A4420*)LogMessageOptions_reflection_);
    delete (*(Deletable_00000001406A4420**)&g_0000000141CFAF60);
    delete (*(Deletable_00000001406A4420**)&FieldOptions_reflection_);
    delete (*(Deletable_00000001406A4420**)&LogFieldOptions_default_instance_);
    delete ((Deletable_00000001406A4420*)LogFieldOptions_reflection_);
    IAllocator* pAllocator = GetAllocator();
    if ((*(void**)&g_0000000141CFB080) != nullptr)
        pAllocator->Free((*(void**)&g_0000000141CFB080));
    pAllocator = GetAllocator();
    if ((*(void**)&g_0000000141CFAF68) != nullptr)
        pAllocator->Free((*(void**)&g_0000000141CFAF68));
    pAllocator = GetAllocator();
    if ((*(void**)&g_0000000141CFAF70) != nullptr)
        pAllocator->Free((*(void**)&g_0000000141CFAF70));
    pAllocator = GetAllocator();
    if ((*(void**)&g_0000000141CFAF48) != nullptr)
        pAllocator->Free((*(void**)&g_0000000141CFAF48));
    pAllocator = GetAllocator();
    if ((*(void**)&g_0000000141CFAF78) != nullptr)
        pAllocator->Free((*(void**)&g_0000000141CFAF78));
}
