// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140D697E0
{
    virtual ~Deletable_0000000140D697E0();
};

extern Deletable_0000000140D697E0* PlayerActivityChanged_default_instance_;   // 0x0000000141DEB888
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* PlayerActivityChanged_reflection_;   // 0x0000000141F64CA0
extern Deletable_0000000140D697E0* g_0000000141DEB880;   // 0x0000000141DEB880
extern const ::google::protobuf::internal::GeneratedMessageReflection* PlayerActivityChanged_SegmentDetails_reflection_;   // 0x0000000141F64CA8

// 0x0000000140D697E0
void sub_0000000140D697E0()
{
    delete PlayerActivityChanged_default_instance_;
    delete ((Deletable_0000000140D697E0*)PlayerActivityChanged_reflection_);
    delete g_0000000141DEB880;
    delete ((Deletable_0000000140D697E0*)PlayerActivityChanged_SegmentDetails_reflection_);
}
