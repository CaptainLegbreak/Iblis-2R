struct Object_14124F840
{
	virtual ~Object_14124F840();
};

extern void* SendNotificationRequest_default_instance_;   // 0x0000000141E10120
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendNotificationRequest_reflection_;   // 0x0000000141F67578

// 0x000000014124F840
void sub_000000014124F840()
{
	delete static_cast<Object_14124F840*>(SendNotificationRequest_default_instance_);
	delete static_cast<Object_14124F840*>((void*)SendNotificationRequest_reflection_);
}
