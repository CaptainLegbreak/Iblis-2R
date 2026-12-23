// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141282EF0
{
    virtual ~Deletable_0000000141282EF0();
};

extern Deletable_0000000141282EF0* g_0000000141E10340;   // 0x0000000141E10340
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* WordFilter_reflection_;   // 0x0000000141F67A20
extern Deletable_0000000141282EF0* g_0000000141E10338;   // 0x0000000141E10338
extern const ::google::protobuf::internal::GeneratedMessageReflection* WordFilters_reflection_;   // 0x0000000141F67A18

// 0x0000000141282EF0
void sub_0000000141282EF0()
{
    delete g_0000000141E10340;
    delete ((Deletable_0000000141282EF0*)WordFilter_reflection_);
    delete g_0000000141E10338;
    delete ((Deletable_0000000141282EF0*)WordFilters_reflection_);
}
