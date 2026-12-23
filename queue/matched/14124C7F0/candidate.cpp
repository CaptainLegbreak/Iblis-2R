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

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// The inlined class operator delete: frees through the global allocator.
inline void Release(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory != nullptr)
        pAllocator->Free(pMemory);
}

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};

extern Deletable_0000000140714120* g_0000000141E10100;   // 0x0000000141E10100
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* UserDescription_reflection_;   // 0x0000000141F67520
extern Deletable_0000000140714120* g_0000000141E10110;   // 0x0000000141E10110
extern void* g_0000000141F67528;   // 0x0000000141F67528
extern const ::google::protobuf::internal::GeneratedMessageReflection* Filter_reflection_;   // 0x0000000141F67548
extern Deletable_0000000140714120* g_0000000141E10108;   // 0x0000000141E10108
// iblis: differs the same default instance; the other unit names it by its own message type
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendNotificationOptions_reflection_;   // 0x0000000141F67518
extern Deletable_0000000140714120* Notification_default_instance_;   // 0x0000000141E10118
extern const ::google::protobuf::internal::GeneratedMessageReflection* Notification_reflection_;   // 0x0000000141F67558

// Shutdown of a generated file's default instances: deletes each one and frees the raw buffer.
// 0x000000014124C7F0
void sub_000000014124C7F0()
{
    delete g_0000000141E10100;
    delete (Deletable_0000000140714120*)((void*)UserDescription_reflection_);
    delete g_0000000141E10110;
    IAllocator* pAllocator = GetAllocator();
    if (g_0000000141F67528)
        pAllocator->Free(g_0000000141F67528);
    delete (Deletable_0000000140714120*)((void*)Filter_reflection_);
    delete g_0000000141E10108;
    delete (Deletable_0000000140714120*)((void*)SendNotificationOptions_reflection_);
    delete Notification_default_instance_;
    delete (Deletable_0000000140714120*)((void*)Notification_reflection_);
}
