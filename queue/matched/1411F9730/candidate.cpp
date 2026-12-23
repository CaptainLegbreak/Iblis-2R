// Protobuf's ShutdownFile: deletes each message's default instance and reflection.
struct D2Object140C60CC0Strc
{
    virtual ~D2Object140C60CC0Strc();
};

struct Deletable_0000000140714120;
extern Deletable_0000000140714120* g_0000000141E0FDE0;   // 0x0000000141E0FDE0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeRequest_reflection_;   // 0x0000000141F66EA0
extern D2Object140C60CC0Strc* SubscribeResponse_default_instance_;   // 0x0000000141E0FDB8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeResponse_reflection_;   // 0x0000000141F66E30
extern Deletable_0000000140714120* g_0000000141E0FDE8;   // 0x0000000141E0FDE8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsubscribeRequest_reflection_;   // 0x0000000141F66E68
extern D2Object140C60CC0Strc* g_0000000141E0FDF0;   // 0x0000000141E0FDF0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetStateRequest_reflection_;   // 0x0000000141F66E60
extern Deletable_0000000140714120* g_0000000141E0FDF8;   // 0x0000000141E0FDF8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetStateResponse_reflection_;   // 0x0000000141F66E40
struct Request_14110F080;
extern Request_14110F080* ChannelAddedNotification_default_instance_;   // 0x0000000141E0FDD0
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelAddedNotification_reflection_;   // 0x0000000141F66E90
struct Message_1411FC360;
extern Message_1411FC360* g_0000000141E0FDC0;   // 0x0000000141E0FDC0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelRemovedNotification_reflection_;   // 0x0000000141F66E70
struct Message1411FD5E0;
extern Message1411FD5E0* ReceivedInvitationAddedNotification_default_instance_;   // 0x0000000141E0FDC8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ReceivedInvitationAddedNotification_reflection_;   // 0x0000000141F66EA8
struct Message;
extern Message* ReceivedInvitationRemovedNotification_default_instance_;   // 0x0000000141E0FDD8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ReceivedInvitationRemovedNotification_reflection_;   // 0x0000000141F66E78

// 0x00000001411F9730
void sub_00000001411F9730()
{
    delete ((D2Object140C60CC0Strc*)g_0000000141E0FDE0);
    delete ((D2Object140C60CC0Strc*)SubscribeRequest_reflection_);
    delete SubscribeResponse_default_instance_;
    delete ((D2Object140C60CC0Strc*)SubscribeResponse_reflection_);
    delete ((D2Object140C60CC0Strc*)g_0000000141E0FDE8);
    delete ((D2Object140C60CC0Strc*)UnsubscribeRequest_reflection_);
    delete g_0000000141E0FDF0;
    delete ((D2Object140C60CC0Strc*)GetStateRequest_reflection_);
    delete ((D2Object140C60CC0Strc*)g_0000000141E0FDF8);
    delete ((D2Object140C60CC0Strc*)GetStateResponse_reflection_);
    delete ((D2Object140C60CC0Strc*)ChannelAddedNotification_default_instance_);
    delete ((D2Object140C60CC0Strc*)ChannelAddedNotification_reflection_);
    delete ((D2Object140C60CC0Strc*)g_0000000141E0FDC0);
    delete ((D2Object140C60CC0Strc*)ChannelRemovedNotification_reflection_);
    delete ((D2Object140C60CC0Strc*)ReceivedInvitationAddedNotification_default_instance_);
    delete ((D2Object140C60CC0Strc*)ReceivedInvitationAddedNotification_reflection_);
    delete ((D2Object140C60CC0Strc*)ReceivedInvitationRemovedNotification_default_instance_);
    delete ((D2Object140C60CC0Strc*)ReceivedInvitationRemovedNotification_reflection_);
}
