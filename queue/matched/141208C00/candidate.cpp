struct Object_141208C00
{
	virtual ~Object_141208C00();
};

extern void* g_0000000141E0FE58;   // 0x0000000141E0FE58
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SemanticVersion_reflection_;   // 0x0000000141F66F80

// 0x0000000141208C00
void sub_0000000141208C00()
{
	delete static_cast<Object_141208C00*>(g_0000000141E0FE58);
	delete static_cast<Object_141208C00*>((void*)SemanticVersion_reflection_);
}
