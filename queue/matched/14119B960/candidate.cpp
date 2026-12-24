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

struct Message
{
    virtual ~Message();
};

namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern Message* ChannelId_default_instance_;   // 0x0000000141E0F9B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelId_reflection_;   // 0x0000000141F66598
extern Message* UniqueChannelType_default_instance_;   // 0x0000000141E0FA00
extern const ::google::protobuf::internal::GeneratedMessageReflection* UniqueChannelType_reflection_;   // 0x0000000141F66680
extern Message* RoleAssignment_default_instance_;   // 0x0000000141E0F9C8
extern const ::google::protobuf::internal::GeneratedMessageReflection* RoleAssignment_reflection_;   // 0x0000000141F66618
extern Message* AttributeAssignment_default_instance_;   // 0x0000000141E0F9D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* AttributeAssignment_reflection_;   // 0x0000000141F66670
extern Message* CreateMemberOptions_default_instance_;   // 0x0000000141E0FA38
extern const ::google::protobuf::internal::GeneratedMessageReflection* CreateMemberOptions_reflection_;   // 0x0000000141F666A0
extern Message* Member_default_instance_;   // 0x0000000141E0F9B0
extern const ::google::protobuf::internal::GeneratedMessageReflection* Member_reflection_;   // 0x0000000141F66588
extern Message* CreateChannelOptions_default_instance_;   // 0x0000000141E0FA20
extern const ::google::protobuf::internal::GeneratedMessageReflection* CreateChannelOptions_reflection_;   // 0x0000000141F665E0
extern Message* PublicChannelType_default_instance_;   // 0x0000000141E0F998
extern const ::google::protobuf::internal::GeneratedMessageReflection* PublicChannelType_reflection_;   // 0x0000000141F66608
extern Message* GetPublicChannelTypesOptions_default_instance_;   // 0x0000000141E0FA30
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetPublicChannelTypesOptions_reflection_;   // 0x0000000141F665B8
extern Message* FindChannelOptions_default_instance_;   // 0x0000000141E0FA08
extern const ::google::protobuf::internal::GeneratedMessageReflection* FindChannelOptions_reflection_;   // 0x0000000141F666A8
extern Message* SendMessageOptions_default_instance_;   // 0x0000000141E0FA10
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendMessageOptions_reflection_;   // 0x0000000141F66600
extern Message* ChannelMessage_default_instance_;   // 0x0000000141E0F9D0
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelMessage_reflection_;   // 0x0000000141F665F8
extern Message* PublicChannelState_default_instance_;   // 0x0000000141E0FA28
extern const ::google::protobuf::internal::GeneratedMessageReflection* PublicChannelState_reflection_;   // 0x0000000141F66630
extern Message* default_instance_;   // 0x0000000141E0F9E0
// iblis: differs only its virtual destructor is used here, through the common base
struct IProvider;
extern IProvider* g_0000000141F66638;   // 0x0000000141F66638
extern const ::google::protobuf::internal::GeneratedMessageReflection* Channel_reflection_;   // 0x0000000141F66648
extern Message* ChannelDescription_default_instance_;   // 0x0000000141E0F9C0
// iblis: differs only its virtual destructor is used here, through the common base
extern IProvider* g_0000000141F66688;   // 0x0000000141F66688
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelDescription_reflection_;   // 0x0000000141F665E8
extern Message* ChannelMembershipState_default_instance_;   // 0x0000000141E0F9F8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelMembershipState_reflection_;   // 0x0000000141F66678
extern Message* ChannelSlot_default_instance_;   // 0x0000000141E0F9F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelSlot_reflection_;   // 0x0000000141F665D8
extern Message* SendInvitationOptions_default_instance_;   // 0x0000000141E0FA40
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendInvitationOptions_reflection_;   // 0x0000000141F665C8
extern Message* MemberDescription_default_instance_;   // 0x0000000141E0F9A0
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberDescription_reflection_;   // 0x0000000141F66640
extern Message* ChannelInvitation_default_instance_;   // 0x0000000141E0F9A8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelInvitation_reflection_;   // 0x0000000141F66628
extern Message* SendSuggestionOptions_default_instance_;   // 0x0000000141E0FA18
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendSuggestionOptions_reflection_;   // 0x0000000141F66690
extern Message* Suggestion_default_instance_;   // 0x0000000141E0F9E8
extern const ::google::protobuf::internal::GeneratedMessageReflection* Suggestion_reflection_;   // 0x0000000141F665D0

// Deletes the default objects and the reflection objects of a protobuf file's messages, and frees two buffers.
// 0x000000014119B960
void sub_000000014119B960()
{
    delete ChannelId_default_instance_;
    delete ((Message*)ChannelId_reflection_);
    delete UniqueChannelType_default_instance_;
    delete ((Message*)UniqueChannelType_reflection_);
    delete RoleAssignment_default_instance_;
    delete ((Message*)RoleAssignment_reflection_);
    delete AttributeAssignment_default_instance_;
    delete ((Message*)AttributeAssignment_reflection_);
    delete CreateMemberOptions_default_instance_;
    delete ((Message*)CreateMemberOptions_reflection_);
    delete Member_default_instance_;
    delete ((Message*)Member_reflection_);
    delete CreateChannelOptions_default_instance_;
    delete ((Message*)CreateChannelOptions_reflection_);
    delete PublicChannelType_default_instance_;
    delete ((Message*)PublicChannelType_reflection_);
    delete GetPublicChannelTypesOptions_default_instance_;
    delete ((Message*)GetPublicChannelTypesOptions_reflection_);
    delete FindChannelOptions_default_instance_;
    delete ((Message*)FindChannelOptions_reflection_);
    delete SendMessageOptions_default_instance_;
    delete ((Message*)SendMessageOptions_reflection_);
    delete ChannelMessage_default_instance_;
    delete ((Message*)ChannelMessage_reflection_);
    delete PublicChannelState_default_instance_;
    delete ((Message*)PublicChannelState_reflection_);
    delete default_instance_;
    IAllocator* pAllocator = GetAllocator();
    if (g_0000000141F66638 != nullptr)
        pAllocator->Free(g_0000000141F66638);
    delete ((Message*)Channel_reflection_);
    delete ChannelDescription_default_instance_;
    pAllocator = GetAllocator();
    if (g_0000000141F66688 != nullptr)
        pAllocator->Free(g_0000000141F66688);
    delete ((Message*)ChannelDescription_reflection_);
    delete ChannelMembershipState_default_instance_;
    delete ((Message*)ChannelMembershipState_reflection_);
    delete ChannelSlot_default_instance_;
    delete ((Message*)ChannelSlot_reflection_);
    delete SendInvitationOptions_default_instance_;
    delete ((Message*)SendInvitationOptions_reflection_);
    delete MemberDescription_default_instance_;
    delete ((Message*)MemberDescription_reflection_);
    delete ChannelInvitation_default_instance_;
    delete ((Message*)ChannelInvitation_reflection_);
    delete SendSuggestionOptions_default_instance_;
    delete ((Message*)SendSuggestionOptions_reflection_);
    delete Suggestion_default_instance_;
    delete ((Message*)Suggestion_reflection_);
}
