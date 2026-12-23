struct Object_140D7D990
{
	virtual ~Object_140D7D990();
};

extern void* TradeTransactionCompleted_default_instance_;   // 0x0000000141DEB900
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* TradeTransactionCompleted_reflection_;   // 0x0000000141F64DF0

// 0x0000000140D7D990
void sub_0000000140D7D990()
{
	delete static_cast<Object_140D7D990*>(TradeTransactionCompleted_default_instance_);
	delete static_cast<Object_140D7D990*>((void*)TradeTransactionCompleted_reflection_);
}
