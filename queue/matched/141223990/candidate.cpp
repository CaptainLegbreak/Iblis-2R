// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141223990
{
    virtual ~Deletable_0000000141223990();
};

extern Deletable_0000000141223990* g_0000000141E0FFA0;   // 0x0000000141E0FFA0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ContentHandleRequest_reflection_;   // 0x0000000141F67230
extern Deletable_0000000141223990* g_0000000141E0FF98;   // 0x0000000141E0FF98
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetTitleIconsRequest_reflection_;   // 0x0000000141F67208
extern Deletable_0000000141223990* g_0000000141E0FF90;   // 0x0000000141E0FF90
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetTitleIconsResponse_reflection_;   // 0x0000000141F67228

// 0x0000000141223990
void sub_0000000141223990()
{
    delete g_0000000141E0FFA0;
    delete ((Deletable_0000000141223990*)ContentHandleRequest_reflection_);
    delete g_0000000141E0FF98;
    delete ((Deletable_0000000141223990*)GetTitleIconsRequest_reflection_);
    delete g_0000000141E0FF90;
    delete ((Deletable_0000000141223990*)GetTitleIconsResponse_reflection_);
}
