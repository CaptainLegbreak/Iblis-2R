struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Owned_1406A91E0* D2RServicesLoginAttempt_default_instance_;   // 0x0000000141CEDB18
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* D2RServicesLoginAttempt_reflection_;   // 0x0000000141E08F68

// 0x00000001406A91E0
void sub_00000001406A91E0()
{
    delete D2RServicesLoginAttempt_default_instance_;
    delete static_cast<Owned_1406A91E0*>((void*)D2RServicesLoginAttempt_reflection_);
}
