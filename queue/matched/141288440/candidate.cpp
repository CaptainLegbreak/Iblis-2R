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

struct Deletable_141288440
{
    virtual ~Deletable_141288440();
};

// A plain object (a string) whose operator delete goes to the engine allocator.
struct Plain_141288440
{
    char aData[0x18];

    static void operator delete(void* pMemory)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pMemory)
            pAllocator->Free(pMemory);
    }
};

extern Deletable_141288440* g_0000000141E10370;   // 0x0000000141E10370
extern Plain_141288440* g_0000000141F67A78;   // 0x0000000141F67A78
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogonOptions_reflection_;   // 0x0000000141F67A88
extern Deletable_141288440* g_0000000141E10368;   // 0x0000000141E10368
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogonRecord_reflection_;   // 0x0000000141F67AA0
extern Deletable_141288440* g_0000000141E10378;   // 0x0000000141E10378
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogonQueueState_reflection_;   // 0x0000000141F67A98

// Deletes the file's default instances and its owned string (a generated message file's shutdown).
// 0x0000000141288440
void sub_0000000141288440()
{
    delete g_0000000141E10370;
    delete g_0000000141F67A78;
    delete ((Deletable_141288440*)LogonOptions_reflection_);
    delete g_0000000141E10368;
    delete ((Deletable_141288440*)LogonRecord_reflection_);
    delete g_0000000141E10378;
    delete ((Deletable_141288440*)LogonQueueState_reflection_);
}
