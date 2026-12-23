// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014126A160
{
    virtual ~Deletable_000000014126A160();
};

extern Deletable_000000014126A160* g_0000000141E10240;   // 0x0000000141E10240
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* NO_RESPONSE_reflection_;   // 0x0000000141F677D8
extern Deletable_000000014126A160* Address_default_instance_;   // 0x0000000141E10250
extern const ::google::protobuf::internal::GeneratedMessageReflection* Address_reflection_;   // 0x0000000141F67838
extern Deletable_000000014126A160* g_0000000141E10248;   // 0x0000000141E10248
extern const ::google::protobuf::internal::GeneratedMessageReflection* ProcessId_reflection_;   // 0x0000000141F677F0
extern Deletable_000000014126A160* ObjectAddress_default_instance_;   // 0x0000000141E10268
extern const ::google::protobuf::internal::GeneratedMessageReflection* ObjectAddress_reflection_;   // 0x0000000141F67820
extern Deletable_000000014126A160* g_0000000141E10230;   // 0x0000000141E10230
extern const ::google::protobuf::internal::GeneratedMessageReflection* NoData_reflection_;   // 0x0000000141F67830
extern Deletable_000000014126A160* ErrorInfo_default_instance_;   // 0x0000000141E10238
extern const ::google::protobuf::internal::GeneratedMessageReflection* ErrorInfo_reflection_;   // 0x0000000141F677C8
extern Deletable_000000014126A160* g_0000000141E10258;   // 0x0000000141E10258
extern const ::google::protobuf::internal::GeneratedMessageReflection* FanoutTarget_reflection_;   // 0x0000000141F67828
extern Deletable_000000014126A160* g_0000000141E10260;   // 0x0000000141E10260
extern const ::google::protobuf::internal::GeneratedMessageReflection* Header_reflection_;   // 0x0000000141F67848

// 0x000000014126A160
void sub_000000014126A160()
{
    delete g_0000000141E10240;
    delete ((Deletable_000000014126A160*)NO_RESPONSE_reflection_);
    delete Address_default_instance_;
    delete ((Deletable_000000014126A160*)Address_reflection_);
    delete g_0000000141E10248;
    delete ((Deletable_000000014126A160*)ProcessId_reflection_);
    delete ObjectAddress_default_instance_;
    delete ((Deletable_000000014126A160*)ObjectAddress_reflection_);
    delete g_0000000141E10230;
    delete ((Deletable_000000014126A160*)NoData_reflection_);
    delete ErrorInfo_default_instance_;
    delete ((Deletable_000000014126A160*)ErrorInfo_reflection_);
    delete g_0000000141E10258;
    delete ((Deletable_000000014126A160*)FanoutTarget_reflection_);
    delete g_0000000141E10260;
    delete ((Deletable_000000014126A160*)Header_reflection_);
}
