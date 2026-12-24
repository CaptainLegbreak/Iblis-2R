// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141201820
{
    virtual ~Deletable_0000000141201820();
};

extern Deletable_0000000141201820* LogonRequest_default_instance_;   // 0x0000000141D21120
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogonRequest_reflection_;   // 0x0000000141E78800
extern Deletable_0000000141201820* g_0000000141D21138;   // 0x0000000141D21138
extern const ::google::protobuf::internal::GeneratedMessageReflection* VerifyAuthTokenRequest_reflection_;   // 0x0000000141E787D0
extern Deletable_0000000141201820* g_0000000141D21130;   // 0x0000000141D21130
extern const ::google::protobuf::internal::GeneratedMessageReflection* GenerateAuthTokenRequest_reflection_;   // 0x0000000141E787E8
extern Deletable_0000000141201820* g_0000000141D21128;   // 0x0000000141D21128
extern const ::google::protobuf::internal::GeneratedMessageReflection* GenerateAuthTokenResponse_reflection_;   // 0x0000000141E787C0

// 0x0000000141201820
void sub_0000000141201820()
{
    delete LogonRequest_default_instance_;
    delete ((Deletable_0000000141201820*)LogonRequest_reflection_);
    delete g_0000000141D21138;
    delete ((Deletable_0000000141201820*)VerifyAuthTokenRequest_reflection_);
    delete g_0000000141D21130;
    delete ((Deletable_0000000141201820*)GenerateAuthTokenRequest_reflection_);
    delete g_0000000141D21128;
    delete ((Deletable_0000000141201820*)GenerateAuthTokenResponse_reflection_);
}
