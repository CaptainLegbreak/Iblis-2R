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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};

extern Deletable_0000000140714120* FileOptions_default_instance_;   // 0x0000000141DEA160
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* FileOptions_reflection_;   // 0x0000000141EFC130
extern Deletable_0000000140714120* g_0000000141DEA288;   // 0x0000000141DEA288
extern const ::google::protobuf::internal::GeneratedMessageReflection* MessageOptions_reflection_;   // 0x0000000141EFC138
extern Deletable_0000000140714120* LogMessageOptions_default_instance_;   // 0x0000000141DEA148
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogMessageOptions_reflection_;   // 0x0000000141EFC120
extern Deletable_0000000140714120* g_0000000141DEA140;   // 0x0000000141DEA140
extern const ::google::protobuf::internal::GeneratedMessageReflection* FieldOptions_reflection_;   // 0x0000000141EFC128
extern Deletable_0000000140714120* LogFieldOptions_default_instance_;   // 0x0000000141DEA168
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogFieldOptions_reflection_;   // 0x0000000141EFC148
struct IProvider;
extern IProvider* g_0000000141DEA178;   // 0x0000000141DEA178
extern IProvider* g_0000000141DEA158;   // 0x0000000141DEA158
extern IProvider* g_0000000141DEA280;   // 0x0000000141DEA280
extern IProvider* g_0000000141DEA150;   // 0x0000000141DEA150
extern IProvider* g_0000000141DEA170;   // 0x0000000141DEA170

// Deletes 10 global objects and frees 5 global buffers (the globals are left as they are).
// 0x0000000140818BB0
void sub_0000000140818BB0()
{
    delete (*(Deletable_0000000140714120**)&FileOptions_default_instance_);
    delete (*(Deletable_0000000140714120**)&FileOptions_reflection_);
    delete (*(Deletable_0000000140714120**)&g_0000000141DEA288);
    delete (*(Deletable_0000000140714120**)&MessageOptions_reflection_);
    delete (*(Deletable_0000000140714120**)&LogMessageOptions_default_instance_);
    delete ((Deletable_0000000140714120*)LogMessageOptions_reflection_);
    delete (*(Deletable_0000000140714120**)&g_0000000141DEA140);
    delete (*(Deletable_0000000140714120**)&FieldOptions_reflection_);
    delete (*(Deletable_0000000140714120**)&LogFieldOptions_default_instance_);
    delete ((Deletable_0000000140714120*)LogFieldOptions_reflection_);
    IAllocator* pAllocator = GetAllocator();
    if ((*(void**)&g_0000000141DEA178) != nullptr)
        pAllocator->Free((*(void**)&g_0000000141DEA178));
    pAllocator = GetAllocator();
    if ((*(void**)&g_0000000141DEA158) != nullptr)
        pAllocator->Free((*(void**)&g_0000000141DEA158));
    pAllocator = GetAllocator();
    if ((*(void**)&g_0000000141DEA280) != nullptr)
        pAllocator->Free((*(void**)&g_0000000141DEA280));
    pAllocator = GetAllocator();
    if ((*(void**)&g_0000000141DEA150) != nullptr)
        pAllocator->Free((*(void**)&g_0000000141DEA150));
    pAllocator = GetAllocator();
    if ((*(void**)&g_0000000141DEA170) != nullptr)
        pAllocator->Free((*(void**)&g_0000000141DEA170));
}
