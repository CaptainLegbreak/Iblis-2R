struct Object_140749EC0
{
	virtual ~Object_140749EC0();
};

extern void* AudioSettings_default_instance_;   // 0x0000000141DDCE58
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* AudioSettings_reflection_;   // 0x0000000141EF8508

// 0x0000000140749EC0
void sub_0000000140749EC0()
{
	delete static_cast<Object_140749EC0*>(AudioSettings_default_instance_);
	delete static_cast<Object_140749EC0*>((void*)AudioSettings_reflection_);
}
