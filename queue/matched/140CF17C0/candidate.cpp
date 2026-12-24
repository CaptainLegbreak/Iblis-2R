struct Object_140CF17C0
{
    virtual ~Object_140CF17C0();
};

extern Object_140CF17C0* UserReportV4_default_instance_;   // 0x0000000141CFC6B0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* UserReportV4_reflection_;   // 0x0000000141E75B38

// 0x0000000140CF17C0
void sub_0000000140CF17C0()
{
    delete UserReportV4_default_instance_;
    delete (Object_140CF17C0*)((void*)UserReportV4_reflection_);
}
