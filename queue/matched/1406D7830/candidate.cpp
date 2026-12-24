struct Object_1406D7830
{
	virtual ~Object_1406D7830();
};

extern void* PlayerReport_default_instance_;   // 0x0000000141CEDC38
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* PlayerReport_reflection_;   // 0x0000000141E09268

// 0x00000001406D7830
void sub_00000001406D7830()
{
	delete static_cast<Object_1406D7830*>(PlayerReport_default_instance_);
	delete static_cast<Object_1406D7830*>((void*)PlayerReport_reflection_);
}
