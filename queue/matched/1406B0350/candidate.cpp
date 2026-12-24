struct Owned_1406B0350
{
    virtual ~Owned_1406B0350();
};

extern Owned_1406B0350* BGSUtilQueryAttempt_default_instance_;   // 0x0000000141CEDB48
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* BGSUtilQueryAttempt_reflection_;   // 0x0000000141E08FD8

// 0x00000001406B0350
void sub_00000001406B0350()
{
    delete BGSUtilQueryAttempt_default_instance_;
    delete static_cast<Owned_1406B0350*>((void*)BGSUtilQueryAttempt_reflection_);
}
