// Protobuf's ShutdownFile: deletes each message's default instance and reflection.
struct D2Object140BE58B0Strc
{
    virtual ~D2Object140BE58B0Strc();
};

struct Deletable_00000001406A4420;
extern Deletable_00000001406A4420* g_0000000141D20BC8;   // 0x0000000141D20BC8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeRequest_reflection_;   // 0x0000000141E77C30
extern D2Object140BE58B0Strc* SubscribeResponse_default_instance_;   // 0x0000000141D20BA8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeResponse_reflection_;   // 0x0000000141E77BC0
extern Deletable_00000001406A4420* g_0000000141D20BD0;   // 0x0000000141D20BD0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsubscribeRequest_reflection_;   // 0x0000000141E77BF8
extern D2Object140BE58B0Strc* g_0000000141D20BC0;   // 0x0000000141D20BC0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetStateRequest_reflection_;   // 0x0000000141E77BF0
extern Deletable_00000001406A4420* g_0000000141D20BB0;   // 0x0000000141D20BB0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetStateResponse_reflection_;   // 0x0000000141E77BD0
struct Request_14108ACA0;
extern Request_14108ACA0* ChannelAddedNotification_default_instance_;   // 0x0000000141D20BA0
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelAddedNotification_reflection_;   // 0x0000000141E77C20
struct Message_141177B20;
extern Message_141177B20* g_0000000141D20B98;   // 0x0000000141D20B98
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelRemovedNotification_reflection_;   // 0x0000000141E77C00
struct Message1411FD5E0;
extern Message1411FD5E0* ReceivedInvitationAddedNotification_default_instance_;   // 0x0000000141D20B90
extern const ::google::protobuf::internal::GeneratedMessageReflection* ReceivedInvitationAddedNotification_reflection_;   // 0x0000000141E77C38
struct Message;
extern Message* ReceivedInvitationRemovedNotification_default_instance_;   // 0x0000000141D20BB8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ReceivedInvitationRemovedNotification_reflection_;   // 0x0000000141E77C08

// 0x0000000141174EF0
void sub_0000000141174EF0()
{
    delete ((D2Object140BE58B0Strc*)g_0000000141D20BC8);
    delete ((D2Object140BE58B0Strc*)SubscribeRequest_reflection_);
    delete SubscribeResponse_default_instance_;
    delete ((D2Object140BE58B0Strc*)SubscribeResponse_reflection_);
    delete ((D2Object140BE58B0Strc*)g_0000000141D20BD0);
    delete ((D2Object140BE58B0Strc*)UnsubscribeRequest_reflection_);
    delete g_0000000141D20BC0;
    delete ((D2Object140BE58B0Strc*)GetStateRequest_reflection_);
    delete ((D2Object140BE58B0Strc*)g_0000000141D20BB0);
    delete ((D2Object140BE58B0Strc*)GetStateResponse_reflection_);
    delete ((D2Object140BE58B0Strc*)ChannelAddedNotification_default_instance_);
    delete ((D2Object140BE58B0Strc*)ChannelAddedNotification_reflection_);
    delete ((D2Object140BE58B0Strc*)g_0000000141D20B98);
    delete ((D2Object140BE58B0Strc*)ChannelRemovedNotification_reflection_);
    delete ((D2Object140BE58B0Strc*)ReceivedInvitationAddedNotification_default_instance_);
    delete ((D2Object140BE58B0Strc*)ReceivedInvitationAddedNotification_reflection_);
    delete ((D2Object140BE58B0Strc*)ReceivedInvitationRemovedNotification_default_instance_);
    delete ((D2Object140BE58B0Strc*)ReceivedInvitationRemovedNotification_reflection_);
}
