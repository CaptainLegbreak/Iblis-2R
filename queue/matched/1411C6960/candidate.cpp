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

struct Default_1411ACBE0
{
    virtual ~Default_1411ACBE0();
};

// A plain object (a string) whose operator delete goes to the engine allocator.
struct Plain_1411C6960
{
    char aData[0x18];

    static void operator delete(void* pMemory)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pMemory)
            pAllocator->Free(pMemory);
    }
};

extern Default_1411ACBE0* g_0000000141E0FB90;   // 0x0000000141E0FB90
extern Plain_1411C6960* g_0000000141F66990;   // 0x0000000141F66990
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* Variant_reflection_;   // 0x0000000141F669A8
extern Default_1411ACBE0* Attribute_default_instance_;   // 0x0000000141E0FB88
extern const ::google::protobuf::internal::GeneratedMessageReflection* Attribute_reflection_;   // 0x0000000141F66998
extern Default_1411ACBE0* g_0000000141E0FB98;   // 0x0000000141E0FB98
extern const ::google::protobuf::internal::GeneratedMessageReflection* AttributeFilter_reflection_;   // 0x0000000141F66988

// Deletes the file's default instances and its owned string (a generated message file's shutdown).
// 0x00000001411C6960
void sub_00000001411C6960()
{
    delete g_0000000141E0FB90;
    delete g_0000000141F66990;
    delete ((Default_1411ACBE0*)Variant_reflection_);
    delete Attribute_default_instance_;
    delete ((Default_1411ACBE0*)Attribute_reflection_);
    delete g_0000000141E0FB98;
    delete ((Default_1411ACBE0*)AttributeFilter_reflection_);
}
