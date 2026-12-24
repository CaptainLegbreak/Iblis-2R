struct Object_1406D3DC0
{
	virtual ~Object_1406D3DC0();
};

extern void* MouseClick_default_instance_;   // 0x0000000141CEDC20
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* MouseClick_reflection_;   // 0x0000000141E09238

// 0x00000001406D3DC0
void sub_00000001406D3DC0()
{
	delete static_cast<Object_1406D3DC0*>(MouseClick_default_instance_);
	delete static_cast<Object_1406D3DC0*>((void*)MouseClick_reflection_);
}
