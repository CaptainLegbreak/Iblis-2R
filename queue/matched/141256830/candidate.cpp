// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141256830
{
    virtual ~Deletable_0000000141256830();
};

extern Deletable_0000000141256830* g_0000000141E10160;   // 0x0000000141E10160
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetEventOptions_reflection_;   // 0x0000000141F67600
extern Deletable_0000000141256830* g_0000000141E10168;   // 0x0000000141E10168
extern const ::google::protobuf::internal::GeneratedMessageReflection* ViewMarker_reflection_;   // 0x0000000141F67620

// 0x0000000141256830
void sub_0000000141256830()
{
    delete g_0000000141E10160;
    delete ((Deletable_0000000141256830*)GetEventOptions_reflection_);
    delete g_0000000141E10168;
    delete ((Deletable_0000000141256830*)ViewMarker_reflection_);
}
