// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411D1E90
{
    virtual ~Deletable_00000001411D1E90();
};

extern Deletable_00000001411D1E90* g_0000000141D20F40;   // 0x0000000141D20F40
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetEventOptions_reflection_;   // 0x0000000141E78390
extern Deletable_00000001411D1E90* g_0000000141D20F38;   // 0x0000000141D20F38
extern const ::google::protobuf::internal::GeneratedMessageReflection* ViewMarker_reflection_;   // 0x0000000141E783B0

// 0x00000001411D1E90
void sub_00000001411D1E90()
{
    delete g_0000000141D20F40;
    delete ((Deletable_00000001411D1E90*)GetEventOptions_reflection_);
    delete g_0000000141D20F38;
    delete ((Deletable_00000001411D1E90*)ViewMarker_reflection_);
}
