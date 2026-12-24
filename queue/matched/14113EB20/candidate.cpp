// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014113EB20
{
    virtual ~Deletable_000000014113EB20();
};

extern Deletable_000000014113EB20* g_0000000141D20930;   // 0x0000000141D20930
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ProcessTaskRequest_reflection_;   // 0x0000000141E776C8
extern Deletable_000000014113EB20* g_0000000141D20948;   // 0x0000000141D20948
extern const ::google::protobuf::internal::GeneratedMessageReflection* ProcessTaskResponse_reflection_;   // 0x0000000141E776E0
extern Deletable_000000014113EB20* GetAllValuesForAttributeRequest_default_instance_;   // 0x0000000141D20940
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAllValuesForAttributeRequest_reflection_;   // 0x0000000141E776B8
extern Deletable_000000014113EB20* g_0000000141D20938;   // 0x0000000141D20938
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAllValuesForAttributeResponse_reflection_;   // 0x0000000141E776B0

// 0x000000014113EB20
void sub_000000014113EB20()
{
    delete g_0000000141D20930;
    delete ((Deletable_000000014113EB20*)ProcessTaskRequest_reflection_);
    delete g_0000000141D20948;
    delete ((Deletable_000000014113EB20*)ProcessTaskResponse_reflection_);
    delete GetAllValuesForAttributeRequest_default_instance_;
    delete ((Deletable_000000014113EB20*)GetAllValuesForAttributeRequest_reflection_);
    delete g_0000000141D20938;
    delete ((Deletable_000000014113EB20*)GetAllValuesForAttributeResponse_reflection_);
}
