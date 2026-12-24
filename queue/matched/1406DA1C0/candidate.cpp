struct Object_1406DA1C0
{
	virtual ~Object_1406DA1C0();
};

extern void* AudioSettings_default_instance_;   // 0x0000000141CEDC48
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* AudioSettings_reflection_;   // 0x0000000141E092A0

// 0x00000001406DA1C0
void sub_00000001406DA1C0()
{
	delete static_cast<Object_1406DA1C0*>(AudioSettings_default_instance_);
	delete static_cast<Object_1406DA1C0*>((void*)AudioSettings_reflection_);
}
