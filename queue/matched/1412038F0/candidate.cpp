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

struct Deletable_1412038F0
{
    virtual ~Deletable_1412038F0();
};

// A plain object (a string) whose operator delete goes to the engine allocator.
struct Plain_1412038F0
{
    char aData[0x18];

    static void operator delete(void* pMemory)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pMemory)
            pAllocator->Free(pMemory);
    }
};

extern Deletable_1412038F0* g_0000000141D21150;   // 0x0000000141D21150
extern Plain_1412038F0* g_0000000141E78808;   // 0x0000000141E78808
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogonOptions_reflection_;   // 0x0000000141E78818
extern Deletable_1412038F0* g_0000000141D21140;   // 0x0000000141D21140
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogonRecord_reflection_;   // 0x0000000141E78830
extern Deletable_1412038F0* g_0000000141D21148;   // 0x0000000141D21148
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogonQueueState_reflection_;   // 0x0000000141E78828

// Deletes the file's default instances and its owned string (a generated message file's shutdown).
// 0x00000001412038F0
void sub_00000001412038F0()
{
    delete g_0000000141D21150;
    delete g_0000000141E78808;
    delete ((Deletable_1412038F0*)LogonOptions_reflection_);
    delete g_0000000141D21140;
    delete ((Deletable_1412038F0*)LogonRecord_reflection_);
    delete g_0000000141D21148;
    delete ((Deletable_1412038F0*)LogonQueueState_reflection_);
}
