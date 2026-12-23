struct Object_140748910
{
	virtual ~Object_140748910();
};

extern void* g_0000000141DDCE50;   // 0x0000000141DDCE50
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* UserData_reflection_;   // 0x0000000141EF84E8

// 0x0000000140748910
void sub_0000000140748910()
{
	delete static_cast<Object_140748910*>(g_0000000141DDCE50);
	delete static_cast<Object_140748910*>((void*)UserData_reflection_);
}
