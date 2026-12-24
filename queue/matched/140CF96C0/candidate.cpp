struct Object_140CF96C0
{
	virtual ~Object_140CF96C0();
};

extern void* TradeTransactionCompleted_default_instance_;   // 0x0000000141CFC6D0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* TradeTransactionCompleted_reflection_;   // 0x0000000141E75B80

// 0x0000000140CF96C0
void sub_0000000140CF96C0()
{
	delete static_cast<Object_140CF96C0*>(TradeTransactionCompleted_default_instance_);
	delete static_cast<Object_140CF96C0*>((void*)TradeTransactionCompleted_reflection_);
}
