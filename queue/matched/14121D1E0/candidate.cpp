// Protobuf's ShutdownFile: deletes each message's default instance and reflection.
struct Deletable_000000014121D1E0
{
    virtual ~Deletable_000000014121D1E0();
};

struct Defaults_141E0FF68
{
    static Deletable_000000014121D1E0* default_instance_;   // 0x0000000141E0FF68
    // iblis: differs deleted here through its virtual destructor; other units name its message type
};
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeRequest_reflection_;   // 0x0000000141F671F0
struct Defaults_141E0FF48
{
    static Deletable_000000014121D1E0* default_instance_;   // 0x0000000141E0FF48
    // iblis: differs deleted here through its virtual destructor; other units name its message type
};
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsubscribeRequest_reflection_;   // 0x0000000141F671A8
struct Defaults_141E0FF58
{
    static Deletable_000000014121D1E0* default_instance_;   // 0x0000000141E0FF58
    // iblis: differs deleted here through its virtual destructor; other units name its message type
};
extern const ::google::protobuf::internal::GeneratedMessageReflection* UpdateRequest_reflection_;   // 0x0000000141F67190
struct Defaults_141E0FF60
{
    static Deletable_000000014121D1E0* default_instance_;   // 0x0000000141E0FF60
    // iblis: differs deleted here through its virtual destructor; other units name its message type
};
extern const ::google::protobuf::internal::GeneratedMessageReflection* QueryRequest_reflection_;   // 0x0000000141F671B0
struct Deletable_0000000140714120;
extern Deletable_0000000140714120* g_0000000141E0FF80;   // 0x0000000141E0FF80
extern const ::google::protobuf::internal::GeneratedMessageReflection* QueryResponse_reflection_;   // 0x0000000141F671E0
struct Defaults_141E0FF50
{
    static Deletable_000000014121D1E0* default_instance_;   // 0x0000000141E0FF50
    // iblis: differs deleted here through its virtual destructor; other units name its message type
};
extern const ::google::protobuf::internal::GeneratedMessageReflection* BatchSubscribeRequest_reflection_;   // 0x0000000141F671D0
struct Defaults_141E0FF88
{
    static Deletable_000000014121D1E0* default_instance_;   // 0x0000000141E0FF88
    // iblis: differs deleted here through its virtual destructor; other units name its message type
};
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeResult_reflection_;   // 0x0000000141F671F8
extern Deletable_0000000140714120* g_0000000141E0FF78;   // 0x0000000141E0FF78
extern const ::google::protobuf::internal::GeneratedMessageReflection* BatchSubscribeResponse_reflection_;   // 0x0000000141F67170
struct Defaults_141E0FF70
{
    static Deletable_000000014121D1E0* default_instance_;   // 0x0000000141E0FF70
    // iblis: differs deleted here through its virtual destructor; other units name its message type
};
extern const ::google::protobuf::internal::GeneratedMessageReflection* BatchUnsubscribeRequest_reflection_;   // 0x0000000141F671C8

// 0x000000014121D1E0
void sub_000000014121D1E0()
{
    delete Defaults_141E0FF68::default_instance_;
    delete ((Deletable_000000014121D1E0*)SubscribeRequest_reflection_);
    delete Defaults_141E0FF48::default_instance_;
    delete ((Deletable_000000014121D1E0*)UnsubscribeRequest_reflection_);
    delete Defaults_141E0FF58::default_instance_;
    delete ((Deletable_000000014121D1E0*)UpdateRequest_reflection_);
    delete Defaults_141E0FF60::default_instance_;
    delete ((Deletable_000000014121D1E0*)QueryRequest_reflection_);
    delete ((Deletable_000000014121D1E0*)((void*)g_0000000141E0FF80));
    delete ((Deletable_000000014121D1E0*)QueryResponse_reflection_);
    delete Defaults_141E0FF50::default_instance_;
    delete ((Deletable_000000014121D1E0*)BatchSubscribeRequest_reflection_);
    delete Defaults_141E0FF88::default_instance_;
    delete ((Deletable_000000014121D1E0*)SubscribeResult_reflection_);
    delete ((Deletable_000000014121D1E0*)((void*)g_0000000141E0FF78));
    delete ((Deletable_000000014121D1E0*)BatchSubscribeResponse_reflection_);
    delete Defaults_141E0FF70::default_instance_;
    delete ((Deletable_000000014121D1E0*)BatchUnsubscribeRequest_reflection_);
}
