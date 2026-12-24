struct Object_1411CAEA0
{
	virtual ~Object_1411CAEA0();
};

extern void* SendNotificationRequest_default_instance_;   // 0x0000000141D20EF8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendNotificationRequest_reflection_;   // 0x0000000141E78308

// 0x00000001411CAEA0
void sub_00000001411CAEA0()
{
	delete static_cast<Object_1411CAEA0*>(SendNotificationRequest_default_instance_);
	delete static_cast<Object_1411CAEA0*>((void*)SendNotificationRequest_reflection_);
}
