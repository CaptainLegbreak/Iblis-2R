// Generated protobuf file shutdown: deletes each message's default instance and its reflection object, and frees the file's metadata arrays, in
// the order the generated code lists them.
struct Deletable_14114C080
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

extern void* g_0000000141D209E0;   // 0x0000000141D209E0
extern void* g_0000000141E77808;   // 0x0000000141E77808
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendInvitationTarget_reflection_;   // 0x0000000141E77818
extern void* g_0000000141D209C8;   // 0x0000000141D209C8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendInvitationOptions_reflection_;   // 0x0000000141E77860
extern void* g_0000000141D20A18;   // 0x0000000141D20A18
extern const ::google::protobuf::internal::GeneratedMessageReflection* AcceptInvitationOptions_reflection_;   // 0x0000000141E778D0
extern void* g_0000000141D20A10;   // 0x0000000141D20A10
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetFriendsOptions_reflection_;   // 0x0000000141E77878
extern void* g_0000000141D20A08;   // 0x0000000141D20A08
extern const ::google::protobuf::internal::GeneratedMessageReflection* UserDescription_reflection_;   // 0x0000000141E77820
struct Inner;
extern Inner* g_0000000141D20A28;   // 0x0000000141D20A28
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern const ::google::protobuf::internal::GeneratedMessageReflection* ReceivedInvitation_reflection_;   // 0x0000000141E778A8
extern void* g_0000000141D209F8;   // 0x0000000141D209F8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SentInvitation_reflection_;   // 0x0000000141E778B0
extern void* g_0000000141D209D0;   // 0x0000000141D209D0
extern const ::google::protobuf::internal::GeneratedMessageReflection* RemovedInvitationAssignment_reflection_;   // 0x0000000141E77810
extern void* g_0000000141D20A20;   // 0x0000000141D20A20
extern const ::google::protobuf::internal::GeneratedMessageReflection* RemovedFriendAssignment_reflection_;   // 0x0000000141E778A0
extern void* g_0000000141D209F0;   // 0x0000000141D209F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* UpdateFriendStateOptions_reflection_;   // 0x0000000141E77888
extern void* g_0000000141D20A00;   // 0x0000000141D20A00
extern const ::google::protobuf::internal::GeneratedMessageReflection* Friend_reflection_;   // 0x0000000141E77880
extern void* g_0000000141D209E8;   // 0x0000000141D209E8
extern const ::google::protobuf::internal::GeneratedMessageReflection* FriendStateAssignment_reflection_;   // 0x0000000141E77800
extern void* g_0000000141D209D8;   // 0x0000000141D209D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* FriendOfFriend_reflection_;   // 0x0000000141E77890

// 0x000000014114C080
void sub_000000014114C080()
{
    if (g_0000000141D209E0)
        ((Deletable_14114C080*)g_0000000141D209E0)->DeletingDestructor(1);
    {
        IAllocator* pAllocator = GetAllocator();
        if (g_0000000141E77808)
            pAllocator->Free(g_0000000141E77808);
    }
    if ((void*)SendInvitationTarget_reflection_)
        ((Deletable_14114C080*)((void*)SendInvitationTarget_reflection_))->DeletingDestructor(1);
    if (g_0000000141D209C8)
        ((Deletable_14114C080*)g_0000000141D209C8)->DeletingDestructor(1);
    if ((void*)SendInvitationOptions_reflection_)
        ((Deletable_14114C080*)((void*)SendInvitationOptions_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20A18)
        ((Deletable_14114C080*)g_0000000141D20A18)->DeletingDestructor(1);
    if ((void*)AcceptInvitationOptions_reflection_)
        ((Deletable_14114C080*)((void*)AcceptInvitationOptions_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20A10)
        ((Deletable_14114C080*)g_0000000141D20A10)->DeletingDestructor(1);
    if ((void*)GetFriendsOptions_reflection_)
        ((Deletable_14114C080*)((void*)GetFriendsOptions_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20A08)
        ((Deletable_14114C080*)g_0000000141D20A08)->DeletingDestructor(1);
    if ((void*)UserDescription_reflection_)
        ((Deletable_14114C080*)((void*)UserDescription_reflection_))->DeletingDestructor(1);
    if ((void*)g_0000000141D20A28)
        ((Deletable_14114C080*)((void*)g_0000000141D20A28))->DeletingDestructor(1);
    if ((void*)ReceivedInvitation_reflection_)
        ((Deletable_14114C080*)((void*)ReceivedInvitation_reflection_))->DeletingDestructor(1);
    if (g_0000000141D209F8)
        ((Deletable_14114C080*)g_0000000141D209F8)->DeletingDestructor(1);
    if ((void*)SentInvitation_reflection_)
        ((Deletable_14114C080*)((void*)SentInvitation_reflection_))->DeletingDestructor(1);
    if (g_0000000141D209D0)
        ((Deletable_14114C080*)g_0000000141D209D0)->DeletingDestructor(1);
    if ((void*)RemovedInvitationAssignment_reflection_)
        ((Deletable_14114C080*)((void*)RemovedInvitationAssignment_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20A20)
        ((Deletable_14114C080*)g_0000000141D20A20)->DeletingDestructor(1);
    if ((void*)RemovedFriendAssignment_reflection_)
        ((Deletable_14114C080*)((void*)RemovedFriendAssignment_reflection_))->DeletingDestructor(1);
    if (g_0000000141D209F0)
        ((Deletable_14114C080*)g_0000000141D209F0)->DeletingDestructor(1);
    if ((void*)UpdateFriendStateOptions_reflection_)
        ((Deletable_14114C080*)((void*)UpdateFriendStateOptions_reflection_))->DeletingDestructor(1);
    if (g_0000000141D20A00)
        ((Deletable_14114C080*)g_0000000141D20A00)->DeletingDestructor(1);
    if ((void*)Friend_reflection_)
        ((Deletable_14114C080*)((void*)Friend_reflection_))->DeletingDestructor(1);
    if (g_0000000141D209E8)
        ((Deletable_14114C080*)g_0000000141D209E8)->DeletingDestructor(1);
    if ((void*)FriendStateAssignment_reflection_)
        ((Deletable_14114C080*)((void*)FriendStateAssignment_reflection_))->DeletingDestructor(1);
    if (g_0000000141D209D8)
        ((Deletable_14114C080*)g_0000000141D209D8)->DeletingDestructor(1);
    if ((void*)FriendOfFriend_reflection_)
        ((Deletable_14114C080*)((void*)FriendOfFriend_reflection_))->DeletingDestructor(1);
}
