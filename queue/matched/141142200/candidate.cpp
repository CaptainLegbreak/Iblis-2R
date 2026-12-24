// Source by chat 2r-cl07 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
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

struct Default_141128520
{
    virtual ~Default_141128520();
};

// A plain object (a string) whose operator delete goes to the engine allocator.
struct Plain_141142200
{
    char aData[0x18];

    static void operator delete(void* pMemory)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pMemory)
            pAllocator->Free(pMemory);
    }
};

extern Default_141128520* g_0000000141D20968;   // 0x0000000141D20968
extern Plain_141142200* g_0000000141E77720;   // 0x0000000141E77720
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* Variant_reflection_;   // 0x0000000141E77738
extern Default_141128520* Attribute_default_instance_;   // 0x0000000141D20960
extern const ::google::protobuf::internal::GeneratedMessageReflection* Attribute_reflection_;   // 0x0000000141E77728
extern Default_141128520* g_0000000141D20970;   // 0x0000000141D20970
extern const ::google::protobuf::internal::GeneratedMessageReflection* AttributeFilter_reflection_;   // 0x0000000141E77718

// Deletes the file's default instances and its owned string (a generated message file's shutdown).
// 0x0000000141142200
void sub_0000000141142200()
{
    delete g_0000000141D20968;
    delete g_0000000141E77720;
    delete ((Default_141128520*)Variant_reflection_);
    delete Attribute_default_instance_;
    delete ((Default_141128520*)Attribute_reflection_);
    delete g_0000000141D20970;
    delete ((Default_141128520*)AttributeFilter_reflection_);
}
