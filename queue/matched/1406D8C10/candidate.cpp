struct Object_1406D8C10
{
	virtual ~Object_1406D8C10();
};

extern void* g_0000000141CEDC40;   // 0x0000000141CEDC40
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* UserData_reflection_;   // 0x0000000141E09280

// 0x00000001406D8C10
void sub_00000001406D8C10()
{
	delete static_cast<Object_1406D8C10*>(g_0000000141CEDC40);
	delete static_cast<Object_1406D8C10*>((void*)UserData_reflection_);
}
