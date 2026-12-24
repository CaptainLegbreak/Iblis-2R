// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411E57C0
{
    virtual ~Deletable_00000001411E57C0();
};

extern Deletable_00000001411E57C0* g_0000000141D21028;   // 0x0000000141D21028
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* NO_RESPONSE_reflection_;   // 0x0000000141E78568
extern Deletable_00000001411E57C0* Address_default_instance_;   // 0x0000000141D21040
extern const ::google::protobuf::internal::GeneratedMessageReflection* Address_reflection_;   // 0x0000000141E785C8
extern Deletable_00000001411E57C0* g_0000000141D21030;   // 0x0000000141D21030
extern const ::google::protobuf::internal::GeneratedMessageReflection* ProcessId_reflection_;   // 0x0000000141E78580
extern Deletable_00000001411E57C0* ObjectAddress_default_instance_;   // 0x0000000141D21008
extern const ::google::protobuf::internal::GeneratedMessageReflection* ObjectAddress_reflection_;   // 0x0000000141E785B0
extern Deletable_00000001411E57C0* g_0000000141D21020;   // 0x0000000141D21020
extern const ::google::protobuf::internal::GeneratedMessageReflection* NoData_reflection_;   // 0x0000000141E785C0
extern Deletable_00000001411E57C0* ErrorInfo_default_instance_;   // 0x0000000141D21018
extern const ::google::protobuf::internal::GeneratedMessageReflection* ErrorInfo_reflection_;   // 0x0000000141E78558
extern Deletable_00000001411E57C0* g_0000000141D21038;   // 0x0000000141D21038
extern const ::google::protobuf::internal::GeneratedMessageReflection* FanoutTarget_reflection_;   // 0x0000000141E785B8
extern Deletable_00000001411E57C0* g_0000000141D21010;   // 0x0000000141D21010
extern const ::google::protobuf::internal::GeneratedMessageReflection* Header_reflection_;   // 0x0000000141E785D8

// 0x00000001411E57C0
void sub_00000001411E57C0()
{
    delete g_0000000141D21028;
    delete ((Deletable_00000001411E57C0*)NO_RESPONSE_reflection_);
    delete Address_default_instance_;
    delete ((Deletable_00000001411E57C0*)Address_reflection_);
    delete g_0000000141D21030;
    delete ((Deletable_00000001411E57C0*)ProcessId_reflection_);
    delete ObjectAddress_default_instance_;
    delete ((Deletable_00000001411E57C0*)ObjectAddress_reflection_);
    delete g_0000000141D21020;
    delete ((Deletable_00000001411E57C0*)NoData_reflection_);
    delete ErrorInfo_default_instance_;
    delete ((Deletable_00000001411E57C0*)ErrorInfo_reflection_);
    delete g_0000000141D21038;
    delete ((Deletable_00000001411E57C0*)FanoutTarget_reflection_);
    delete g_0000000141D21010;
    delete ((Deletable_00000001411E57C0*)Header_reflection_);
}
