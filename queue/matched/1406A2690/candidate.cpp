struct Owned_1406A2690
{
    virtual ~Owned_1406A2690();
};

extern Owned_1406A2690* BGSLoginAttempt_default_instance_;   // 0x0000000141CEDB00
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* BGSLoginAttempt_reflection_;   // 0x0000000141E08B18

// 0x00000001406A2690
void sub_00000001406A2690()
{
    delete BGSLoginAttempt_default_instance_;
    delete static_cast<Owned_1406A2690*>((void*)BGSLoginAttempt_reflection_);
}
