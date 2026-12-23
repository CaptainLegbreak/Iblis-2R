struct Owned_140720050
{
    virtual ~Owned_140720050();
};

extern Owned_140720050* BGSUtilQueryAttempt_default_instance_;   // 0x0000000141DDCD58
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* BGSUtilQueryAttempt_reflection_;   // 0x0000000141EF8240

// 0x0000000140720050
void sub_0000000140720050()
{
    delete BGSUtilQueryAttempt_default_instance_;
    delete static_cast<Owned_140720050*>((void*)BGSUtilQueryAttempt_reflection_);
}
