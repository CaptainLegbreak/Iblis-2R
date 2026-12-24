// Protobuf's ShutdownFile: deletes each message's default instance and reflection.
struct Deletable_0000000141198970
{
    virtual ~Deletable_0000000141198970();
};

struct Defaults_141D20D38
{
    static Deletable_0000000141198970* default_instance_;   // 0x0000000141D20D38
    // iblis: differs deleted here through its virtual destructor; other units name its message type
};
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeRequest_reflection_;   // 0x0000000141E77F80
struct Defaults_141D20D40
{
    static Deletable_0000000141198970* default_instance_;   // 0x0000000141D20D40
    // iblis: differs deleted here through its virtual destructor; other units name its message type
};
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsubscribeRequest_reflection_;   // 0x0000000141E77F38
struct Defaults_141D20D48
{
    static Deletable_0000000141198970* default_instance_;   // 0x0000000141D20D48
    // iblis: differs deleted here through its virtual destructor; other units name its message type
};
extern const ::google::protobuf::internal::GeneratedMessageReflection* UpdateRequest_reflection_;   // 0x0000000141E77F20
struct Defaults_141D20D58
{
    static Deletable_0000000141198970* default_instance_;   // 0x0000000141D20D58
    // iblis: differs deleted here through its virtual destructor; other units name its message type
};
extern const ::google::protobuf::internal::GeneratedMessageReflection* QueryRequest_reflection_;   // 0x0000000141E77F40
struct Deletable_00000001406A4420;
extern Deletable_00000001406A4420* g_0000000141D20D30;   // 0x0000000141D20D30
extern const ::google::protobuf::internal::GeneratedMessageReflection* QueryResponse_reflection_;   // 0x0000000141E77F70
struct Defaults_141D20D50
{
    static Deletable_0000000141198970* default_instance_;   // 0x0000000141D20D50
    // iblis: differs deleted here through its virtual destructor; other units name its message type
};
extern const ::google::protobuf::internal::GeneratedMessageReflection* BatchSubscribeRequest_reflection_;   // 0x0000000141E77F60
struct Defaults_141D20D28
{
    static Deletable_0000000141198970* default_instance_;   // 0x0000000141D20D28
    // iblis: differs deleted here through its virtual destructor; other units name its message type
};
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeResult_reflection_;   // 0x0000000141E77F88
extern Deletable_00000001406A4420* g_0000000141D20D20;   // 0x0000000141D20D20
extern const ::google::protobuf::internal::GeneratedMessageReflection* BatchSubscribeResponse_reflection_;   // 0x0000000141E77F00
struct Defaults_141D20D60
{
    static Deletable_0000000141198970* default_instance_;   // 0x0000000141D20D60
    // iblis: differs deleted here through its virtual destructor; other units name its message type
};
extern const ::google::protobuf::internal::GeneratedMessageReflection* BatchUnsubscribeRequest_reflection_;   // 0x0000000141E77F58

// 0x0000000141198970
void sub_0000000141198970()
{
    delete Defaults_141D20D38::default_instance_;
    delete ((Deletable_0000000141198970*)SubscribeRequest_reflection_);
    delete Defaults_141D20D40::default_instance_;
    delete ((Deletable_0000000141198970*)UnsubscribeRequest_reflection_);
    delete Defaults_141D20D48::default_instance_;
    delete ((Deletable_0000000141198970*)UpdateRequest_reflection_);
    delete Defaults_141D20D58::default_instance_;
    delete ((Deletable_0000000141198970*)QueryRequest_reflection_);
    delete ((Deletable_0000000141198970*)((void*)g_0000000141D20D30));
    delete ((Deletable_0000000141198970*)QueryResponse_reflection_);
    delete Defaults_141D20D50::default_instance_;
    delete ((Deletable_0000000141198970*)BatchSubscribeRequest_reflection_);
    delete Defaults_141D20D28::default_instance_;
    delete ((Deletable_0000000141198970*)SubscribeResult_reflection_);
    delete ((Deletable_0000000141198970*)((void*)g_0000000141D20D20));
    delete ((Deletable_0000000141198970*)BatchSubscribeResponse_reflection_);
    delete Defaults_141D20D60::default_instance_;
    delete ((Deletable_0000000141198970*)BatchUnsubscribeRequest_reflection_);
}
