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

struct Object
{
    virtual ~Object();
};
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
struct IProvider;
extern Object* BGSFieldOptions_default_instance_;   // 0x0000000141E103D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* BGSFieldOptions_reflection_;   // 0x0000000141F67AF8
extern Object* g_0000000141E103B8;   // 0x0000000141E103B8
extern IProvider* g_0000000141F67B90;   // 0x0000000141F67B90
extern const ::google::protobuf::internal::GeneratedMessageReflection* FieldRestriction_reflection_;   // 0x0000000141F67B00
struct RepeatedFieldRestriction_14128EC70
{
    static Object* default_instance_;   // 0x0000000141E103A0
};
extern IProvider* g_0000000141F67B50;   // 0x0000000141F67B50
extern const ::google::protobuf::internal::GeneratedMessageReflection* RepeatedFieldRestriction_reflection_;   // 0x0000000141F67B40
extern Object* SignedFieldRestriction_default_instance_;   // 0x0000000141E103A8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SignedFieldRestriction_reflection_;   // 0x0000000141F67B48
extern Object* UnsignedFieldRestriction_default_instance_;   // 0x0000000141E103D0
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsignedFieldRestriction_reflection_;   // 0x0000000141F67B58
extern Object* FloatFieldRestriction_default_instance_;   // 0x0000000141E103E0
extern const ::google::protobuf::internal::GeneratedMessageReflection* FloatFieldRestriction_reflection_;   // 0x0000000141F67B08
struct StringFieldRestriction_14128EC70
{
    static Object* default_instance_;   // 0x0000000141E103B0
};
extern const ::google::protobuf::internal::GeneratedMessageReflection* StringFieldRestriction_reflection_;   // 0x0000000141F67B78
extern Object* g_0000000141E103C0;   // 0x0000000141E103C0
extern const ::google::protobuf::internal::GeneratedMessageReflection* EntityIdRestriction_reflection_;   // 0x0000000141F67B18
extern Object* g_0000000141E103C8;   // 0x0000000141E103C8
extern const ::google::protobuf::internal::GeneratedMessageReflection* MessageFieldRestriction_reflection_;   // 0x0000000141F67B70
extern IProvider* g_0000000141E10398;   // 0x0000000141E10398
extern IProvider* g_0000000141E103E8;   // 0x0000000141E103E8

// Deletes 18 global objects and frees 4 global buffers (the globals are left as they are).
// 0x000000014128EC70
void sub_000000014128EC70()
{
    delete (*(Object**)&BGSFieldOptions_default_instance_);
    delete (*(Object**)&BGSFieldOptions_reflection_);
    delete (*(Object**)&g_0000000141E103B8);
    GetAllocator();
    if ((*(void**)&g_0000000141F67B90) != nullptr)
        g_pAllocator->Free((*(void**)&g_0000000141F67B90));
    delete (*(Object**)&FieldRestriction_reflection_);
    delete (*(Object**)&RepeatedFieldRestriction_14128EC70::default_instance_);
    GetAllocator();
    if ((*(void**)&g_0000000141F67B50) != nullptr)
        g_pAllocator->Free((*(void**)&g_0000000141F67B50));
    delete (*(Object**)&RepeatedFieldRestriction_reflection_);
    delete (*(Object**)&SignedFieldRestriction_default_instance_);
    delete (*(Object**)&SignedFieldRestriction_reflection_);
    delete (*(Object**)&UnsignedFieldRestriction_default_instance_);
    delete (*(Object**)&UnsignedFieldRestriction_reflection_);
    delete (*(Object**)&FloatFieldRestriction_default_instance_);
    delete (*(Object**)&FloatFieldRestriction_reflection_);
    delete (*(Object**)&StringFieldRestriction_14128EC70::default_instance_);
    delete (*(Object**)&StringFieldRestriction_reflection_);
    delete (*(Object**)&g_0000000141E103C0);
    delete (*(Object**)&EntityIdRestriction_reflection_);
    delete (*(Object**)&g_0000000141E103C8);
    delete (*(Object**)&MessageFieldRestriction_reflection_);
    GetAllocator();
    if ((*(void**)&g_0000000141E10398) != nullptr)
        g_pAllocator->Free((*(void**)&g_0000000141E10398));
    GetAllocator();
    if ((*(void**)&g_0000000141E103E8) != nullptr)
        g_pAllocator->Free((*(void**)&g_0000000141E103E8));
}
