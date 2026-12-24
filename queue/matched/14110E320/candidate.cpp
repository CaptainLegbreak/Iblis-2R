// Generated protobuf file shutdown: deletes each message's default instance and its reflection object, and frees the file's metadata arrays, in
// the order the generated code lists them.
struct Deletable_14110E320
{
    virtual void DeletingDestructor(unsigned int nFlags);
};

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

struct Deletable_00000001406A4420;
extern Deletable_00000001406A4420* g_0000000141D20730;   // 0x0000000141D20730
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* RichPresenceLocalizationKey_reflection_;   // 0x0000000141E772A0
extern Deletable_00000001406A4420* g_0000000141D20738;   // 0x0000000141D20738
extern const ::google::protobuf::internal::GeneratedMessageReflection* FieldKey_reflection_;   // 0x0000000141E772B8
extern void* Field_default_instance_;   // 0x0000000141D20720
extern const ::google::protobuf::internal::GeneratedMessageReflection* Field_reflection_;   // 0x0000000141E772A8
struct Message_141112480;
extern Message_141112480* FieldOperation_default_instance_;   // 0x0000000141D20750
extern const ::google::protobuf::internal::GeneratedMessageReflection* FieldOperation_reflection_;   // 0x0000000141E772B0
extern void* g_0000000141D20748;   // 0x0000000141D20748
extern const ::google::protobuf::internal::GeneratedMessageReflection* PresenceState_reflection_;   // 0x0000000141E77298
struct Message141195EF0;
extern Message141195EF0* ChannelState_default_instance_;   // 0x0000000141D20728
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelState_reflection_;   // 0x0000000141E77290
extern void* g_0000000141D20740;   // 0x0000000141D20740

// 0x000000014110E320
void sub_000000014110E320()
{
    if ((void*)g_0000000141D20730)
        ((Deletable_14110E320*)((void*)g_0000000141D20730))->DeletingDestructor(1);
    if ((void*)RichPresenceLocalizationKey_reflection_)
        ((Deletable_14110E320*)((void*)RichPresenceLocalizationKey_reflection_))->DeletingDestructor(1);
    if ((void*)g_0000000141D20738)
        ((Deletable_14110E320*)((void*)g_0000000141D20738))->DeletingDestructor(1);
    if ((void*)FieldKey_reflection_)
        ((Deletable_14110E320*)((void*)FieldKey_reflection_))->DeletingDestructor(1);
    if (Field_default_instance_)
        ((Deletable_14110E320*)Field_default_instance_)->DeletingDestructor(1);
    if ((void*)Field_reflection_)
        ((Deletable_14110E320*)((void*)Field_reflection_))->DeletingDestructor(1);
    if ((void*)FieldOperation_default_instance_)
        ((Deletable_14110E320*)((void*)FieldOperation_default_instance_))->DeletingDestructor(1);
    if ((void*)FieldOperation_reflection_)
        ((Deletable_14110E320*)((void*)FieldOperation_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20748)
        ((Deletable_14110E320*)g_0000000141D20748)->DeletingDestructor(1);
    if ((void*)PresenceState_reflection_)
        ((Deletable_14110E320*)((void*)PresenceState_reflection_))->DeletingDestructor(1);
    if ((void*)ChannelState_default_instance_)
        ((Deletable_14110E320*)((void*)ChannelState_default_instance_))->DeletingDestructor(1);
    if ((void*)ChannelState_reflection_)
        ((Deletable_14110E320*)((void*)ChannelState_reflection_))->DeletingDestructor(1);
    {
        IAllocator* pAllocator = GetAllocator();
        if (g_0000000141D20740)
            pAllocator->Free(g_0000000141D20740);
    }
}
