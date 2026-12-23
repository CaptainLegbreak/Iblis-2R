// Generated protobuf file shutdown: deletes each message's default instance and its reflection object, and frees the file's metadata arrays, in
// the order the generated code lists them.
struct Deletable_1411928D0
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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Deletable_0000000140714120;
extern Deletable_0000000140714120* g_0000000141E0F958;   // 0x0000000141E0F958
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* RichPresenceLocalizationKey_reflection_;   // 0x0000000141F66510
extern Deletable_0000000140714120* g_0000000141E0F960;   // 0x0000000141E0F960
extern const ::google::protobuf::internal::GeneratedMessageReflection* FieldKey_reflection_;   // 0x0000000141F66528
extern void* Field_default_instance_;   // 0x0000000141E0F978
extern const ::google::protobuf::internal::GeneratedMessageReflection* Field_reflection_;   // 0x0000000141F66518
struct Message_141196B40;
extern Message_141196B40* FieldOperation_default_instance_;   // 0x0000000141E0F948
extern const ::google::protobuf::internal::GeneratedMessageReflection* FieldOperation_reflection_;   // 0x0000000141F66520
extern void* g_0000000141E0F950;   // 0x0000000141E0F950
extern const ::google::protobuf::internal::GeneratedMessageReflection* PresenceState_reflection_;   // 0x0000000141F66508
struct Message141195EF0;
extern Message141195EF0* ChannelState_default_instance_;   // 0x0000000141E0F970
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelState_reflection_;   // 0x0000000141F66500
extern void* g_0000000141E0F968;   // 0x0000000141E0F968

// 0x00000001411928D0
void sub_00000001411928D0()
{
    if ((void*)g_0000000141E0F958)
        ((Deletable_1411928D0*)((void*)g_0000000141E0F958))->DeletingDestructor(1);
    if ((void*)RichPresenceLocalizationKey_reflection_)
        ((Deletable_1411928D0*)((void*)RichPresenceLocalizationKey_reflection_))->DeletingDestructor(1);
    if ((void*)g_0000000141E0F960)
        ((Deletable_1411928D0*)((void*)g_0000000141E0F960))->DeletingDestructor(1);
    if ((void*)FieldKey_reflection_)
        ((Deletable_1411928D0*)((void*)FieldKey_reflection_))->DeletingDestructor(1);
    if (Field_default_instance_)
        ((Deletable_1411928D0*)Field_default_instance_)->DeletingDestructor(1);
    if ((void*)Field_reflection_)
        ((Deletable_1411928D0*)((void*)Field_reflection_))->DeletingDestructor(1);
    if ((void*)FieldOperation_default_instance_)
        ((Deletable_1411928D0*)((void*)FieldOperation_default_instance_))->DeletingDestructor(1);
    if ((void*)FieldOperation_reflection_)
        ((Deletable_1411928D0*)((void*)FieldOperation_reflection_))->DeletingDestructor(1);
    if (g_0000000141E0F950)
        ((Deletable_1411928D0*)g_0000000141E0F950)->DeletingDestructor(1);
    if ((void*)PresenceState_reflection_)
        ((Deletable_1411928D0*)((void*)PresenceState_reflection_))->DeletingDestructor(1);
    if ((void*)ChannelState_default_instance_)
        ((Deletable_1411928D0*)((void*)ChannelState_default_instance_))->DeletingDestructor(1);
    if ((void*)ChannelState_reflection_)
        ((Deletable_1411928D0*)((void*)ChannelState_reflection_))->DeletingDestructor(1);
    {
        IAllocator* pAllocator = GetAllocator();
        if (g_0000000141E0F968)
            pAllocator->Free(g_0000000141E0F968);
    }
}
