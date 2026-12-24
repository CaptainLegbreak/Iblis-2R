// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411C0820
{
    virtual ~Deletable_00000001411C0820();
};

extern Deletable_00000001411C0820* g_0000000141D20EC0;   // 0x0000000141D20EC0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* FriendAddedNotification_reflection_;   // 0x0000000141E78288
extern Deletable_00000001411C0820* g_0000000141D20ED0;   // 0x0000000141D20ED0
extern const ::google::protobuf::internal::GeneratedMessageReflection* FriendRemovedNotification_reflection_;   // 0x0000000141E78278
extern Deletable_00000001411C0820* g_0000000141D20EA8;   // 0x0000000141D20EA8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ReceivedInvitationAddedNotification_reflection_;   // 0x0000000141E78298
extern Deletable_00000001411C0820* g_0000000141D20EB8;   // 0x0000000141D20EB8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ReceivedInvitationRemovedNotification_reflection_;   // 0x0000000141E78270
extern Deletable_00000001411C0820* g_0000000141D20EC8;   // 0x0000000141D20EC8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SentInvitationAddedNotification_reflection_;   // 0x0000000141E78290
extern Deletable_00000001411C0820* g_0000000141D20EA0;   // 0x0000000141D20EA0
extern const ::google::protobuf::internal::GeneratedMessageReflection* SentInvitationRemovedNotification_reflection_;   // 0x0000000141E78238
extern Deletable_00000001411C0820* g_0000000141D20EB0;   // 0x0000000141D20EB0
extern const ::google::protobuf::internal::GeneratedMessageReflection* UpdateFriendStateNotification_reflection_;   // 0x0000000141E78240

// 0x00000001411C0820
void sub_00000001411C0820()
{
    delete g_0000000141D20EC0;
    delete ((Deletable_00000001411C0820*)FriendAddedNotification_reflection_);
    delete g_0000000141D20ED0;
    delete ((Deletable_00000001411C0820*)FriendRemovedNotification_reflection_);
    delete g_0000000141D20EA8;
    delete ((Deletable_00000001411C0820*)ReceivedInvitationAddedNotification_reflection_);
    delete g_0000000141D20EB8;
    delete ((Deletable_00000001411C0820*)ReceivedInvitationRemovedNotification_reflection_);
    delete g_0000000141D20EC8;
    delete ((Deletable_00000001411C0820*)SentInvitationAddedNotification_reflection_);
    delete g_0000000141D20EA0;
    delete ((Deletable_00000001411C0820*)SentInvitationRemovedNotification_reflection_);
    delete g_0000000141D20EB0;
    delete ((Deletable_00000001411C0820*)UpdateFriendStateNotification_reflection_);
}
