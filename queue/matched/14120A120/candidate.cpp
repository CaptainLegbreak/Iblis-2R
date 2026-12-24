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

struct Object
{
    virtual ~Object();
};
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
struct IProvider;
extern Object* BGSFieldOptions_default_instance_;   // 0x0000000141D21170
extern const ::google::protobuf::internal::GeneratedMessageReflection* BGSFieldOptions_reflection_;   // 0x0000000141E78888
extern Object* g_0000000141D211A8;   // 0x0000000141D211A8
extern IProvider* g_0000000141E78920;   // 0x0000000141E78920
extern const ::google::protobuf::internal::GeneratedMessageReflection* FieldRestriction_reflection_;   // 0x0000000141E78890
struct RepeatedFieldRestriction_14120A120
{
    static Object* default_instance_;   // 0x0000000141D21198
};
extern IProvider* g_0000000141E788E0;   // 0x0000000141E788E0
extern const ::google::protobuf::internal::GeneratedMessageReflection* RepeatedFieldRestriction_reflection_;   // 0x0000000141E788D0
extern Object* SignedFieldRestriction_default_instance_;   // 0x0000000141D21190
extern const ::google::protobuf::internal::GeneratedMessageReflection* SignedFieldRestriction_reflection_;   // 0x0000000141E788D8
extern Object* UnsignedFieldRestriction_default_instance_;   // 0x0000000141D211B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsignedFieldRestriction_reflection_;   // 0x0000000141E788E8
extern Object* FloatFieldRestriction_default_instance_;   // 0x0000000141D21188
extern const ::google::protobuf::internal::GeneratedMessageReflection* FloatFieldRestriction_reflection_;   // 0x0000000141E78898
struct StringFieldRestriction_14120A120
{
    static Object* default_instance_;   // 0x0000000141D211A0
};
extern const ::google::protobuf::internal::GeneratedMessageReflection* StringFieldRestriction_reflection_;   // 0x0000000141E78908
extern Object* g_0000000141D211C0;   // 0x0000000141D211C0
extern const ::google::protobuf::internal::GeneratedMessageReflection* EntityIdRestriction_reflection_;   // 0x0000000141E788A8
extern Object* g_0000000141D211B0;   // 0x0000000141D211B0
extern const ::google::protobuf::internal::GeneratedMessageReflection* MessageFieldRestriction_reflection_;   // 0x0000000141E78900
extern IProvider* g_0000000141D21180;   // 0x0000000141D21180
extern IProvider* g_0000000141D21178;   // 0x0000000141D21178

// Deletes 18 global objects and frees 4 global buffers (the globals are left as they are).
// 0x000000014120A120
void sub_000000014120A120()
{
    delete (*(Object**)&BGSFieldOptions_default_instance_);
    delete (*(Object**)&BGSFieldOptions_reflection_);
    delete (*(Object**)&g_0000000141D211A8);
    GetAllocator();
    if ((*(void**)&g_0000000141E78920) != nullptr)
        g_pAllocator->Free((*(void**)&g_0000000141E78920));
    delete (*(Object**)&FieldRestriction_reflection_);
    delete (*(Object**)&RepeatedFieldRestriction_14120A120::default_instance_);
    GetAllocator();
    if ((*(void**)&g_0000000141E788E0) != nullptr)
        g_pAllocator->Free((*(void**)&g_0000000141E788E0));
    delete (*(Object**)&RepeatedFieldRestriction_reflection_);
    delete (*(Object**)&SignedFieldRestriction_default_instance_);
    delete (*(Object**)&SignedFieldRestriction_reflection_);
    delete (*(Object**)&UnsignedFieldRestriction_default_instance_);
    delete (*(Object**)&UnsignedFieldRestriction_reflection_);
    delete (*(Object**)&FloatFieldRestriction_default_instance_);
    delete (*(Object**)&FloatFieldRestriction_reflection_);
    delete (*(Object**)&StringFieldRestriction_14120A120::default_instance_);
    delete (*(Object**)&StringFieldRestriction_reflection_);
    delete (*(Object**)&g_0000000141D211C0);
    delete (*(Object**)&EntityIdRestriction_reflection_);
    delete (*(Object**)&g_0000000141D211B0);
    delete (*(Object**)&MessageFieldRestriction_reflection_);
    GetAllocator();
    if ((*(void**)&g_0000000141D21180) != nullptr)
        g_pAllocator->Free((*(void**)&g_0000000141D21180));
    GetAllocator();
    if ((*(void**)&g_0000000141D21178) != nullptr)
        g_pAllocator->Free((*(void**)&g_0000000141D21178));
}
