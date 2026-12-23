// 0x00000001411C9820: protobuf_ShutdownFile for a generated .pb.cc: deletes each message type's default instance.
struct Message_1411C9820
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

struct Message_141E0FBA0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
    static Message_141E0FBA0* default_instance_;   // 0x0000000141E0FBA0
};
extern void* g_0000000141E0FBA8;   // 0x0000000141E0FBA8
// iblis: differs each default instance is deleted through its virtual destructor, whatever its message type
struct Deletable_0000000140714120;
extern Deletable_0000000140714120* g_0000000141E0FBB0;   // 0x0000000141E0FBB0
extern Deletable_0000000140714120* g_0000000141E0FBB8;   // 0x0000000141E0FBB8
extern Deletable_0000000140714120* VersionInfo_default_instance_;   // 0x0000000141E0FBC0
struct Message_141E0FBC8
{
    virtual void* DeletingDestructor(unsigned int nFlags);
    static Message_141E0FBC8* default_instance_;   // 0x0000000141E0FBC8
};
extern Deletable_0000000140714120* g_0000000141E0FBD0;   // 0x0000000141E0FBD0
extern Deletable_0000000140714120* g_0000000141E0FBD8;   // 0x0000000141E0FBD8
extern Deletable_0000000140714120* g_0000000141E0FBE0;   // 0x0000000141E0FBE0
extern Deletable_0000000140714120* g_0000000141E0FBE8;   // 0x0000000141E0FBE8
extern Message_1411C9820* LogonResult_reflection_;   // 0x0000000141F669C0
extern Message_1411C9820* VersionInfo_reflection_;   // 0x0000000141F669C8
extern Message_1411C9820* GenerateWebCredentialsResponse_reflection_;   // 0x0000000141F669D8
extern Message_1411C9820* ServerStateChangeRequest_reflection_;   // 0x0000000141F669E0
extern Message_1411C9820* LogonQueueUpdateRequest_reflection_;   // 0x0000000141F669F0
extern Message_1411C9820* GenerateWebCredentialsRequest_reflection_;   // 0x0000000141F66A08
extern Message_1411C9820* VersionInfoNotification_reflection_;   // 0x0000000141F66A30
extern Message_1411C9820* LogonUpdateRequest_reflection_;   // 0x0000000141F66A40
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogonRequest_reflection_;   // 0x0000000141F66A50
extern const ::google::protobuf::internal::GeneratedMessageReflection* VerifyWebCredentialsRequest_reflection_;   // 0x0000000141F66A60

// 0x00000001411C9820
void sub_00000001411C9820()
{
    if ((Message_1411C9820*)((void*)g_0000000141E0FBB0))
        ((Message_1411C9820*)((void*)g_0000000141E0FBB0))->DeletingDestructor(1);
    if ((Message_1411C9820*)LogonRequest_reflection_)
        ((Message_1411C9820*)LogonRequest_reflection_)->DeletingDestructor(1);
    if (Message_141E0FBA0::default_instance_)
        Message_141E0FBA0::default_instance_->DeletingDestructor(1);
    if (LogonResult_reflection_)
        LogonResult_reflection_->DeletingDestructor(1);
    if ((Message_1411C9820*)((void*)g_0000000141E0FBE8))
        ((Message_1411C9820*)((void*)g_0000000141E0FBE8))->DeletingDestructor(1);
    if (LogonUpdateRequest_reflection_)
        LogonUpdateRequest_reflection_->DeletingDestructor(1);
    if ((Message_1411C9820*)((void*)g_0000000141E0FBE0))
        ((Message_1411C9820*)((void*)g_0000000141E0FBE0))->DeletingDestructor(1);
    if (LogonQueueUpdateRequest_reflection_)
        LogonQueueUpdateRequest_reflection_->DeletingDestructor(1);
    if ((Message_1411C9820*)((void*)g_0000000141E0FBB8))
        ((Message_1411C9820*)((void*)g_0000000141E0FBB8))->DeletingDestructor(1);
    if (ServerStateChangeRequest_reflection_)
        ServerStateChangeRequest_reflection_->DeletingDestructor(1);
    if ((Message_1411C9820*)((void*)VersionInfo_default_instance_))
        ((Message_1411C9820*)((void*)VersionInfo_default_instance_))->DeletingDestructor(1);
    if (VersionInfo_reflection_)
        VersionInfo_reflection_->DeletingDestructor(1);
    if (Message_141E0FBC8::default_instance_)
        Message_141E0FBC8::default_instance_->DeletingDestructor(1);
    if (VersionInfoNotification_reflection_)
        VersionInfoNotification_reflection_->DeletingDestructor(1);
    if ((Message_1411C9820*)((void*)g_0000000141E0FBD0))
        ((Message_1411C9820*)((void*)g_0000000141E0FBD0))->DeletingDestructor(1);
    if (GenerateWebCredentialsRequest_reflection_)
        GenerateWebCredentialsRequest_reflection_->DeletingDestructor(1);
    if ((Message_1411C9820*)((void*)g_0000000141E0FBD8))
        ((Message_1411C9820*)((void*)g_0000000141E0FBD8))->DeletingDestructor(1);
    if (GenerateWebCredentialsResponse_reflection_)
        GenerateWebCredentialsResponse_reflection_->DeletingDestructor(1);
    if ((Message_1411C9820*)g_0000000141E0FBA8)
        ((Message_1411C9820*)g_0000000141E0FBA8)->DeletingDestructor(1);
    if ((Message_1411C9820*)VerifyWebCredentialsRequest_reflection_)
        ((Message_1411C9820*)VerifyWebCredentialsRequest_reflection_)->DeletingDestructor(1);
}
