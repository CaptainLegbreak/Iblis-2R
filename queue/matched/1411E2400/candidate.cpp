// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411E2400
{
    virtual ~Deletable_00000001411E2400();
};

extern Deletable_00000001411E2400* g_0000000141D20FF8;   // 0x0000000141D20FF8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* RPCMethodConfig_reflection_;   // 0x0000000141E78540
extern Deletable_00000001411E2400* g_0000000141D21000;   // 0x0000000141D21000
extern const ::google::protobuf::internal::GeneratedMessageReflection* RPCMeterConfig_reflection_;   // 0x0000000141E78550

// 0x00000001411E2400
void sub_00000001411E2400()
{
    delete g_0000000141D20FF8;
    delete ((Deletable_00000001411E2400*)RPCMethodConfig_reflection_);
    delete g_0000000141D21000;
    delete ((Deletable_00000001411E2400*)RPCMeterConfig_reflection_);
}
