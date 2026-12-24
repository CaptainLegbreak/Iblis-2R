// 0x00000001411450C0: protobuf_ShutdownFile for a generated .pb.cc: deletes each message type's default instance.
struct Message_1411450C0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

struct Message_141D20978
{
    virtual void* DeletingDestructor(unsigned int nFlags);
    static Message_141D20978* default_instance_;   // 0x0000000141D20978
};
extern void* g_0000000141D20990;   // 0x0000000141D20990
// iblis: differs each default instance is deleted through its virtual destructor, whatever its message type
struct Deletable_00000001406A4420;
extern Deletable_00000001406A4420* g_0000000141D20998;   // 0x0000000141D20998
extern Deletable_00000001406A4420* g_0000000141D209A0;   // 0x0000000141D209A0
extern Deletable_00000001406A4420* VersionInfo_default_instance_;   // 0x0000000141D209A8
struct Message_141D209B0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
    static Message_141D209B0* default_instance_;   // 0x0000000141D209B0
};
extern Deletable_00000001406A4420* g_0000000141D209C0;   // 0x0000000141D209C0
extern Deletable_00000001406A4420* g_0000000141D209B8;   // 0x0000000141D209B8
extern Deletable_00000001406A4420* g_0000000141D20980;   // 0x0000000141D20980
extern Deletable_00000001406A4420* g_0000000141D20988;   // 0x0000000141D20988
extern Message_1411450C0* LogonResult_reflection_;   // 0x0000000141E77750
extern Message_1411450C0* VersionInfo_reflection_;   // 0x0000000141E77758
extern Message_1411450C0* GenerateWebCredentialsResponse_reflection_;   // 0x0000000141E77768
extern Message_1411450C0* ServerStateChangeRequest_reflection_;   // 0x0000000141E77770
extern Message_1411450C0* LogonQueueUpdateRequest_reflection_;   // 0x0000000141E77780
extern Message_1411450C0* GenerateWebCredentialsRequest_reflection_;   // 0x0000000141E77798
extern Message_1411450C0* VersionInfoNotification_reflection_;   // 0x0000000141E777C0
extern Message_1411450C0* LogonUpdateRequest_reflection_;   // 0x0000000141E777D0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogonRequest_reflection_;   // 0x0000000141E777E0
extern const ::google::protobuf::internal::GeneratedMessageReflection* VerifyWebCredentialsRequest_reflection_;   // 0x0000000141E777F0

// 0x00000001411450C0
void sub_00000001411450C0()
{
    if ((Message_1411450C0*)((void*)g_0000000141D20998))
        ((Message_1411450C0*)((void*)g_0000000141D20998))->DeletingDestructor(1);
    if ((Message_1411450C0*)LogonRequest_reflection_)
        ((Message_1411450C0*)LogonRequest_reflection_)->DeletingDestructor(1);
    if (Message_141D20978::default_instance_)
        Message_141D20978::default_instance_->DeletingDestructor(1);
    if (LogonResult_reflection_)
        LogonResult_reflection_->DeletingDestructor(1);
    if ((Message_1411450C0*)((void*)g_0000000141D20988))
        ((Message_1411450C0*)((void*)g_0000000141D20988))->DeletingDestructor(1);
    if (LogonUpdateRequest_reflection_)
        LogonUpdateRequest_reflection_->DeletingDestructor(1);
    if ((Message_1411450C0*)((void*)g_0000000141D20980))
        ((Message_1411450C0*)((void*)g_0000000141D20980))->DeletingDestructor(1);
    if (LogonQueueUpdateRequest_reflection_)
        LogonQueueUpdateRequest_reflection_->DeletingDestructor(1);
    if ((Message_1411450C0*)((void*)g_0000000141D209A0))
        ((Message_1411450C0*)((void*)g_0000000141D209A0))->DeletingDestructor(1);
    if (ServerStateChangeRequest_reflection_)
        ServerStateChangeRequest_reflection_->DeletingDestructor(1);
    if ((Message_1411450C0*)((void*)VersionInfo_default_instance_))
        ((Message_1411450C0*)((void*)VersionInfo_default_instance_))->DeletingDestructor(1);
    if (VersionInfo_reflection_)
        VersionInfo_reflection_->DeletingDestructor(1);
    if (Message_141D209B0::default_instance_)
        Message_141D209B0::default_instance_->DeletingDestructor(1);
    if (VersionInfoNotification_reflection_)
        VersionInfoNotification_reflection_->DeletingDestructor(1);
    if ((Message_1411450C0*)((void*)g_0000000141D209C0))
        ((Message_1411450C0*)((void*)g_0000000141D209C0))->DeletingDestructor(1);
    if (GenerateWebCredentialsRequest_reflection_)
        GenerateWebCredentialsRequest_reflection_->DeletingDestructor(1);
    if ((Message_1411450C0*)((void*)g_0000000141D209B8))
        ((Message_1411450C0*)((void*)g_0000000141D209B8))->DeletingDestructor(1);
    if (GenerateWebCredentialsResponse_reflection_)
        GenerateWebCredentialsResponse_reflection_->DeletingDestructor(1);
    if ((Message_1411450C0*)g_0000000141D20990)
        ((Message_1411450C0*)g_0000000141D20990)->DeletingDestructor(1);
    if ((Message_1411450C0*)VerifyWebCredentialsRequest_reflection_)
        ((Message_1411450C0*)VerifyWebCredentialsRequest_reflection_)->DeletingDestructor(1);
}
