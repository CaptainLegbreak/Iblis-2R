// 0x0000000141272D20: protobuf_ShutdownFile for a generated .pb.cc: deletes each message type's default instance.
struct Message_141272D20
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

struct Message_141E10278
{
    virtual void* DeletingDestructor(unsigned int nFlags);
    static Message_141E10278* default_instance_;   // 0x0000000141E10278
};
extern Message_141272D20* g_0000000141E10280;   // 0x0000000141E10280
extern Message_141272D20* g_0000000141E10288;   // 0x0000000141E10288
struct Message_141E10290
{
    virtual void* DeletingDestructor(unsigned int nFlags);
    static Message_141E10290* default_instance_;   // 0x0000000141E10290
};
struct Message_141E10298
{
    virtual void* DeletingDestructor(unsigned int nFlags);
    static Message_141E10298* default_instance_;   // 0x0000000141E10298
};
extern Message_141272D20* g_0000000141E102A0;   // 0x0000000141E102A0
extern Message_141272D20* g_0000000141E102A8;   // 0x0000000141E102A8
extern Message_141272D20* g_0000000141E102B0;   // 0x0000000141E102B0
struct Message_141E102B8
{
    virtual void* DeletingDestructor(unsigned int nFlags);
    static Message_141E102B8* default_instance_;   // 0x0000000141E102B8
};
extern Message_141272D20* g_0000000141E102C0;   // 0x0000000141E102C0
extern Message_141272D20* g_0000000141E102C8;   // 0x0000000141E102C8
extern Message_141272D20* g_0000000141E102D0;   // 0x0000000141E102D0
extern Message_141272D20* BindRequest_reflection_;   // 0x0000000141F67868
extern Message_141272D20* EchoRequest_reflection_;   // 0x0000000141F67880
extern Message_141272D20* EchoResponse_reflection_;   // 0x0000000141F67890
extern Message_141272D20* DisconnectRequest_reflection_;   // 0x0000000141F678A0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ClientSdkVersionInfo_reflection_;   // 0x0000000141F678C0
extern const ::google::protobuf::internal::GeneratedMessageReflection* BoundService_reflection_;   // 0x0000000141F678C8
extern const ::google::protobuf::internal::GeneratedMessageReflection* DisconnectNotification_reflection_;   // 0x0000000141F678D0
extern const ::google::protobuf::internal::GeneratedMessageReflection* ConnectRequest_reflection_;   // 0x0000000141F678D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* BindResponse_reflection_;   // 0x0000000141F678F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* EncryptRequest_reflection_;   // 0x0000000141F67908
extern const ::google::protobuf::internal::GeneratedMessageReflection* ConnectionMeteringContentHandles_reflection_;   // 0x0000000141F67920
extern const ::google::protobuf::internal::GeneratedMessageReflection* ConnectResponse_reflection_;   // 0x0000000141F67928

// 0x0000000141272D20
void sub_0000000141272D20()
{
    if (Message_141E102B8::default_instance_)
        Message_141E102B8::default_instance_->DeletingDestructor(1);
    if ((Message_141272D20*)ClientSdkVersionInfo_reflection_)
        ((Message_141272D20*)ClientSdkVersionInfo_reflection_)->DeletingDestructor(1);
    if (Message_141E10298::default_instance_)
        Message_141E10298::default_instance_->DeletingDestructor(1);
    if ((Message_141272D20*)ConnectRequest_reflection_)
        ((Message_141272D20*)ConnectRequest_reflection_)->DeletingDestructor(1);
    if (g_0000000141E10280)
        g_0000000141E10280->DeletingDestructor(1);
    if ((Message_141272D20*)ConnectionMeteringContentHandles_reflection_)
        ((Message_141272D20*)ConnectionMeteringContentHandles_reflection_)->DeletingDestructor(1);
    if (Message_141E10278::default_instance_)
        Message_141E10278::default_instance_->DeletingDestructor(1);
    if ((Message_141272D20*)ConnectResponse_reflection_)
        ((Message_141272D20*)ConnectResponse_reflection_)->DeletingDestructor(1);
    if (g_0000000141E102D0)
        g_0000000141E102D0->DeletingDestructor(1);
    if ((Message_141272D20*)BoundService_reflection_)
        ((Message_141272D20*)BoundService_reflection_)->DeletingDestructor(1);
    if (g_0000000141E102A8)
        g_0000000141E102A8->DeletingDestructor(1);
    if (BindRequest_reflection_)
        BindRequest_reflection_->DeletingDestructor(1);
    if (g_0000000141E102A0)
        g_0000000141E102A0->DeletingDestructor(1);
    if ((Message_141272D20*)BindResponse_reflection_)
        ((Message_141272D20*)BindResponse_reflection_)->DeletingDestructor(1);
    if (Message_141E10290::default_instance_)
        Message_141E10290::default_instance_->DeletingDestructor(1);
    if (EchoRequest_reflection_)
        EchoRequest_reflection_->DeletingDestructor(1);
    if (g_0000000141E102C8)
        g_0000000141E102C8->DeletingDestructor(1);
    if (EchoResponse_reflection_)
        EchoResponse_reflection_->DeletingDestructor(1);
    if (g_0000000141E10288)
        g_0000000141E10288->DeletingDestructor(1);
    if (DisconnectRequest_reflection_)
        DisconnectRequest_reflection_->DeletingDestructor(1);
    if (g_0000000141E102B0)
        g_0000000141E102B0->DeletingDestructor(1);
    if ((Message_141272D20*)DisconnectNotification_reflection_)
        ((Message_141272D20*)DisconnectNotification_reflection_)->DeletingDestructor(1);
    if (g_0000000141E102C0)
        g_0000000141E102C0->DeletingDestructor(1);
    if ((Message_141272D20*)EncryptRequest_reflection_)
        ((Message_141272D20*)EncryptRequest_reflection_)->DeletingDestructor(1);
}
