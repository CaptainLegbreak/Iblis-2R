struct Object_1406D1920
{
	virtual ~Object_1406D1920();
};

extern void* CharacterDeleted_default_instance_;   // 0x0000000141CEDC10
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* CharacterDeleted_reflection_;   // 0x0000000141E09208

// 0x00000001406D1920
void sub_00000001406D1920()
{
	delete static_cast<Object_1406D1920*>(CharacterDeleted_default_instance_);
	delete static_cast<Object_1406D1920*>((void*)CharacterDeleted_reflection_);
}
