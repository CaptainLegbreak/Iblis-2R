// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141266DA0
{
    virtual ~Deletable_0000000141266DA0();
};

extern Deletable_0000000141266DA0* g_0000000141E10228;   // 0x0000000141E10228
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* RPCMethodConfig_reflection_;   // 0x0000000141F677B0
extern Deletable_0000000141266DA0* g_0000000141E10220;   // 0x0000000141E10220
extern const ::google::protobuf::internal::GeneratedMessageReflection* RPCMeterConfig_reflection_;   // 0x0000000141F677C0

// 0x0000000141266DA0
void sub_0000000141266DA0()
{
    delete g_0000000141E10228;
    delete ((Deletable_0000000141266DA0*)RPCMethodConfig_reflection_);
    delete g_0000000141E10220;
    delete ((Deletable_0000000141266DA0*)RPCMeterConfig_reflection_);
}
