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

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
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

struct Deletable_00000001406A4420
{
    virtual ~Deletable_00000001406A4420();
};

extern Deletable_00000001406A4420* g_0000000141D20EF0;   // 0x0000000141D20EF0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* UserDescription_reflection_;   // 0x0000000141E782B0
extern Deletable_00000001406A4420* g_0000000141D20EE0;   // 0x0000000141D20EE0
extern void* g_0000000141E782B8;   // 0x0000000141E782B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* Filter_reflection_;   // 0x0000000141E782D8
extern Deletable_00000001406A4420* g_0000000141D20EE8;   // 0x0000000141D20EE8
// iblis: differs the same default instance; the other unit names it by its own message type
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendNotificationOptions_reflection_;   // 0x0000000141E782A8
extern Deletable_00000001406A4420* Notification_default_instance_;   // 0x0000000141D20ED8
extern const ::google::protobuf::internal::GeneratedMessageReflection* Notification_reflection_;   // 0x0000000141E782E8

// Shutdown of a generated file's default instances: deletes each one and frees the raw buffer.
// 0x00000001411C7E50
void sub_00000001411C7E50()
{
    delete g_0000000141D20EF0;
    delete (Deletable_00000001406A4420*)((void*)UserDescription_reflection_);
    delete g_0000000141D20EE0;
    IAllocator* pAllocator = GetAllocator();
    if (g_0000000141E782B8)
        pAllocator->Free(g_0000000141E782B8);
    delete (Deletable_00000001406A4420*)((void*)Filter_reflection_);
    delete g_0000000141D20EE8;
    delete (Deletable_00000001406A4420*)((void*)SendNotificationOptions_reflection_);
    delete Notification_default_instance_;
    delete (Deletable_00000001406A4420*)((void*)Notification_reflection_);
}
