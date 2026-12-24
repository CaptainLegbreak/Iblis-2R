// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014119F120
{
    virtual ~Deletable_000000014119F120();
};

extern Deletable_000000014119F120* g_0000000141D20D70;   // 0x0000000141D20D70
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ContentHandleRequest_reflection_;   // 0x0000000141E77FC0
extern Deletable_000000014119F120* g_0000000141D20D68;   // 0x0000000141D20D68
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetTitleIconsRequest_reflection_;   // 0x0000000141E77F98
extern Deletable_000000014119F120* g_0000000141D20D78;   // 0x0000000141D20D78
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetTitleIconsResponse_reflection_;   // 0x0000000141E77FB8

// 0x000000014119F120
void sub_000000014119F120()
{
    delete g_0000000141D20D70;
    delete ((Deletable_000000014119F120*)ContentHandleRequest_reflection_);
    delete g_0000000141D20D68;
    delete ((Deletable_000000014119F120*)GetTitleIconsRequest_reflection_);
    delete g_0000000141D20D78;
    delete ((Deletable_000000014119F120*)GetTitleIconsResponse_reflection_);
}
