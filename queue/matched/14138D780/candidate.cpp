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

struct Deletable_14138D780
{
    virtual ~Deletable_14138D780();
};

// A plain object (a string) whose operator delete goes to the engine allocator.
struct Plain_14138D780
{
    char aData[0x18];

    static void operator delete(void* pMemory)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pMemory)
            pAllocator->Free(pMemory);
    }
};

extern Deletable_14138D780* g_0000000141D217E0;   // 0x0000000141D217E0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* LimitedTimeEventStatus_reflection_;   // 0x0000000141E791B8
extern Deletable_14138D780* g_0000000141D217E8;   // 0x0000000141D217E8
extern Plain_14138D780* g_0000000141E791B0;   // 0x0000000141E791B0
extern const ::google::protobuf::internal::GeneratedMessageReflection* LimitedTimeEventModifier_reflection_;   // 0x0000000141E791A0
extern Deletable_14138D780* g_0000000141D217D8;   // 0x0000000141D217D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* LimitedTimeEventIntegerParam_reflection_;   // 0x0000000141E791A8

// Deletes the file's default instances and its owned string (a generated message file's shutdown).
// 0x000000014138D780
void sub_000000014138D780()
{
    delete g_0000000141D217E0;
    delete ((Deletable_14138D780*)LimitedTimeEventStatus_reflection_);
    delete g_0000000141D217E8;
    delete g_0000000141E791B0;
    delete ((Deletable_14138D780*)LimitedTimeEventModifier_reflection_);
    delete g_0000000141D217D8;
    delete ((Deletable_14138D780*)LimitedTimeEventIntegerParam_reflection_);
}
