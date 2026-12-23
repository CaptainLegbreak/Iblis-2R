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

struct Deletable_14141C5A0
{
    virtual ~Deletable_14141C5A0();
};

// A plain object (a string) whose operator delete goes to the engine allocator.
struct Plain_14141C5A0
{
    char aData[0x18];

    static void operator delete(void* pMemory)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pMemory)
            pAllocator->Free(pMemory);
    }
};

extern Deletable_14141C5A0* g_0000000141E109F0;   // 0x0000000141E109F0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* LimitedTimeEventStatus_reflection_;   // 0x0000000141F68428
extern Deletable_14141C5A0* g_0000000141E109E8;   // 0x0000000141E109E8
extern Plain_14141C5A0* g_0000000141F68420;   // 0x0000000141F68420
extern const ::google::protobuf::internal::GeneratedMessageReflection* LimitedTimeEventModifier_reflection_;   // 0x0000000141F68410
extern Deletable_14141C5A0* g_0000000141E109F8;   // 0x0000000141E109F8
extern const ::google::protobuf::internal::GeneratedMessageReflection* LimitedTimeEventIntegerParam_reflection_;   // 0x0000000141F68418

// Deletes the file's default instances and its owned string (a generated message file's shutdown).
// 0x000000014141C5A0
void sub_000000014141C5A0()
{
    delete g_0000000141E109F0;
    delete ((Deletable_14141C5A0*)LimitedTimeEventStatus_reflection_);
    delete g_0000000141E109E8;
    delete g_0000000141F68420;
    delete ((Deletable_14141C5A0*)LimitedTimeEventModifier_reflection_);
    delete g_0000000141E109F8;
    delete ((Deletable_14141C5A0*)LimitedTimeEventIntegerParam_reflection_);
}
