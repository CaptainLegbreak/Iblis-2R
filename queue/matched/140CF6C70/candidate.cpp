struct Object_140CF6C70
{
	virtual ~Object_140CF6C70();
};

extern void* PerformanceDecreaseUpdate_default_instance_;   // 0x0000000141CFC6C8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* PerformanceDecreaseUpdate_reflection_;   // 0x0000000141E75B78

// 0x0000000140CF6C70
void sub_0000000140CF6C70()
{
	delete static_cast<Object_140CF6C70*>(PerformanceDecreaseUpdate_default_instance_);
	delete static_cast<Object_140CF6C70*>((void*)PerformanceDecreaseUpdate_reflection_);
}
